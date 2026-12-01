// =====================================================================
// NormalParcel.h —— 普通快递（5 元/kg）
// =====================================================================
#ifndef NORMAL_PARCEL_H
#define NORMAL_PARCEL_H

#include "Parcel.h"

class NormalParcel : public Parcel {
private:
    double weightKg_;

public:
    NormalParcel();
    NormalParcel(const std::string& id,
                 const std::string& sender,
                 const std::string& receiver,
                 const std::string& sendTime,
                 const std::string& description,
                 double weightKg);

    double      getPrice()       const override;
    std::string category()       const override;
    std::string extraSerialize() const override;
    bool        extraDeserialize(const std::vector<std::string>& v) override;

    double getWeightKg() const;
};

#endif // NORMAL_PARCEL_H
