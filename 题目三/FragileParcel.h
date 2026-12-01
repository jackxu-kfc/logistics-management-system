// =====================================================================
// FragileParcel.h —— 易碎品（8 元/kg）
// =====================================================================
#ifndef FRAGILE_PARCEL_H
#define FRAGILE_PARCEL_H

#include "Parcel.h"

class FragileParcel : public Parcel {
private:
    double weightKg_;   // 重量（公斤）

public:
    FragileParcel();
    FragileParcel(const std::string& id,
                  const std::string& sender,
                  const std::string& receiver,
                  const std::string& sendTime,
                  const std::string& description,
                  double weightKg);

    // 多态接口
    double      getPrice()       const override;
    std::string category()       const override;
    std::string extraSerialize() const override;
    bool        extraDeserialize(const std::vector<std::string>& v) override;

    double getWeightKg() const;
};

#endif // FRAGILE_PARCEL_H
