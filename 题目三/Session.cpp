// =====================================================================
// Session.cpp —— 服务端会话实现
// =====================================================================
#include "Session.h"

#include "Admin.h"
#include "BookParcel.h"
#include "Courier.h"
#include "FragileParcel.h"
#include "NormalParcel.h"
#include "User.h"
#include "Util.h"

#include <iostream>
#include <utility>

Session::Session(NetSocket sock, DataStore* store)
    : sock_(std::move(sock)), store_(store) {}

void Session::serve() {
    std::string line;
    while (sock_.recvLine(line)) {
        if (line.empty()) continue;
        handle(line);
        if (!sock_.valid()) return;
    }
}

void Session::handle(const std::string& cmd) {
    auto v = Util::split(cmd, '|');
    if (v.empty()) { replyErr("空命令"); return; }
    const std::string& op = v[0];

    if      (op == "LOGIN")               cmdLogin(v);
    else if (op == "SEND")                cmdSend(v);
    else if (op == "LIST_PENDING_PICKUP") cmdListPendingPickup();
    else if (op == "ASSIGN")              cmdAssign(v);
    else if (op == "PICKUP")              cmdPickup(v);
    else if (op == "LIST_TO_SIGN")        cmdListToSign();
    else if (op == "SIGN")                cmdSign(v);
    else if (op == "LOGOUT")              cmdLogout();
    else if (op == "QUIT") {
        replyOk();
        sock_.closeIt();
    } else {
        replyErr("未知命令: " + op);
    }
}

// -------- 应答 --------
void Session::replyOk()                          { sock_.sendLine("OK"); }
void Session::replyOkLine(const std::string& d)  { sock_.sendLine("OK|" + d); }
void Session::replyErr(const std::string& m)     { sock_.sendLine("ERR|" + m); }
void Session::beginMulti()                       { sock_.sendLine("OK"); }
void Session::writeRow(const std::string& row)   { sock_.sendLine(row); }
void Session::endMulti()                         { sock_.sendLine("END"); }

// -------- 权限 --------
bool Session::requireLogin() {
    if (!curUser_) { replyErr("未登录"); return false; }
    return true;
}

bool Session::requireRole(const std::string& role) {
    if (!requireLogin()) return false;
    if (curRole_ != role) {
        replyErr("权限不足，需要角色 " + role);
        return false;
    }
    return true;
}

// -------- 命令实现 --------
void Session::cmdLogin(const std::vector<std::string>& v) {
    if (v.size() < 4) { replyErr("用法 LOGIN|role|username|password"); return; }
    const std::string& role = v[1];
    const std::string& un   = v[2];
    const std::string& pw   = v[3];
    auto a = store_->getAccount(un);
    if (!a || a->role() != role || !a->checkPassword(pw)) {
        replyErr("账号或密码错误");
        return;
    }
    curUser_ = a;
    curRole_ = role;
    replyOkLine("登录成功 " + a->getName());
}

void Session::cmdSend(const std::vector<std::string>& v) {
    if (!requireRole("USER")) return;
    if (v.size() < 5) { replyErr("用法 SEND|to|category|amount|description"); return; }
    const std::string& to       = v[1];
    const std::string& category = v[2];
    double amount               = Util::parseDouble(v[3], -1);
    const std::string& desc     = v[4];

    if (amount <= 0) { replyErr("非法的重量/数量"); return; }
    auto recv = store_->getAccount(to);
    if (!recv || recv->role() != "USER") { replyErr("收件用户不存在"); return; }
    if (to == curUser_->getUsername())   { replyErr("不能寄给自己"); return; }
    if (Util::containsForbidden(desc))   { replyErr("描述含非法字符"); return; }

    std::shared_ptr<Parcel> p;
    std::string id = store_->generateParcelId();
    std::string now = Util::nowTimeStr();
    if (category == "FRAGILE") {
        p = std::make_shared<FragileParcel>(id, curUser_->getUsername(), to,
                                            now, desc, amount);
    } else if (category == "BOOK") {
        p = std::make_shared<BookParcel>(id, curUser_->getUsername(), to,
                                         now, desc, static_cast<int>(amount));
    } else if (category == "NORMAL") {
        p = std::make_shared<NormalParcel>(id, curUser_->getUsername(), to,
                                           now, desc, amount);
    } else {
        replyErr("未知类别: " + category); return;
    }
    double price = p->getPrice();
    if (curUser_->getBalance() < price) {
        replyErr("余额不足，需要 " + std::to_string(price)); return;
    }
    auto admin = store_->findAdmin();
    if (!admin) { replyErr("系统错误：缺少管理员"); return; }
    if (!curUser_->deduct(price)) { replyErr("扣款失败"); return; }
    admin->deposit(price);
    p->cachePrice(price);
    store_->addParcel(p);
    store_->persistAll();

    replyOkLine(id + "|" + std::to_string(price));
}

void Session::cmdListPendingPickup() {
    if (!requireRole("ADMIN")) return;
    beginMulti();
    for (auto& p : store_->allParcels()) {
        if (p->getStatus() == Parcel::PENDING_PICKUP &&
            (p->getCourier() == "-" || p->getCourier().empty())) {
            writeRow(parcelToRow(p));
        }
    }
    endMulti();
}

void Session::cmdAssign(const std::vector<std::string>& v) {
    if (!requireRole("ADMIN")) return;
    if (v.size() < 3) { replyErr("用法 ASSIGN|parcelId|courier"); return; }
    auto p = store_->getParcel(v[1]);
    if (!p) { replyErr("快递不存在"); return; }
    if (p->getStatus() != Parcel::PENDING_PICKUP) {
        replyErr("仅可分配待揽收的快递"); return;
    }
    auto c = store_->getAccount(v[2]);
    if (!c || c->role() != "COURIER") { replyErr("快递员不存在"); return; }
    p->assignCourier(v[2]);
    store_->persistAll();
    replyOk();
}

void Session::cmdPickup(const std::vector<std::string>& v) {
    if (!requireRole("COURIER")) return;
    if (v.size() < 2) { replyErr("用法 PICKUP|parcelId"); return; }
    auto p = store_->getParcel(v[1]);
    if (!p) { replyErr("快递不存在"); return; }
    if (p->getCourier() != curUser_->getUsername()) {
        replyErr("此快递未分配给您"); return;
    }
    if (p->getStatus() != Parcel::PENDING_PICKUP) {
        replyErr("非待揽收状态"); return;
    }
    auto admin = store_->findAdmin();
    double cut = p->getCachedPrice() * 0.5;
    if (admin && admin->deduct(cut)) {
        curUser_->deposit(cut);
    }
    p->markPickedUp();
    store_->persistAll();
    replyOkLine(std::to_string(cut));
}

void Session::cmdListToSign() {
    if (!requireRole("USER")) return;
    beginMulti();
    for (auto& p : store_->allParcels()) {
        if (p->getReceiver() == curUser_->getUsername() &&
            p->getStatus() == Parcel::PENDING_RECEIVE) {
            writeRow(parcelToRow(p));
        }
    }
    endMulti();
}

void Session::cmdSign(const std::vector<std::string>& v) {
    if (!requireRole("USER")) return;
    if (v.size() < 2) { replyErr("用法 SIGN|parcelId"); return; }
    auto p = store_->getParcel(v[1]);
    if (!p) { replyErr("快递不存在"); return; }
    if (p->getReceiver() != curUser_->getUsername()) {
        replyErr("此快递不属于您"); return;
    }
    if (p->getStatus() != Parcel::PENDING_RECEIVE) {
        replyErr("非待签收状态"); return;
    }
    p->markSigned(Util::nowTimeStr());
    store_->persistAll();
    replyOk();
}

void Session::cmdLogout() {
    curUser_.reset();
    curRole_.clear();
    replyOk();
}

std::string Session::parcelToRow(const std::shared_ptr<Parcel>& p) const {
    // id|category|status|sender|receiver|courier|sendTime|price|description
    std::vector<std::string> row = {
        p->getId(),
        p->category(),
        std::to_string(static_cast<int>(p->getStatus())),
        p->getSender(),
        p->getReceiver(),
        p->getCourier(),
        p->getSendTime(),
        std::to_string(p->getCachedPrice()),
        p->getDescription()
    };
    return Util::join(row, '|');
}
