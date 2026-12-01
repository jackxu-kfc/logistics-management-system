// =====================================================================
// BookParcel.h —— 图书（2 元/本）
// =====================================================================
#ifndef BOOK_PARCEL_H
#define BOOK_PARCEL_H

#include "Parcel.h"

class BookParcel : public Parcel {
private:
    int count_;   // 本数

public:
    BookParcel();
    BookParcel(const std::string& id,
               const std::string& sender,
               const std::string& receiver,
               const std::string& sendTime,
               const std::string& description,
               int count);

    double      getPrice()       const override;
    std::string category()       const override;
    std::string extraSerialize() const override;
    bool        extraDeserialize(const std::vector<std::string>& v) override;

    int getCount() const;
};

#endif // BOOK_PARCEL_H
