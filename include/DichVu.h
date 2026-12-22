#pragma once

#include "model/ThucThe.h"
#include "ctdl/Chuoi.h"
#include "tienich/Tien.h"

class DichVu : public ThucThe
{
private:
    Chuoi tenDichVu;
    double donGia;

public:
    DichVu();

    DichVu(
        int id,
        const Chuoi& tenDichVu,
        double donGia
    );

    const Chuoi& getTenDichVu() const noexcept;
    double getDonGia() const noexcept;
    Tien getGiaTien() const noexcept;

    void setTenDichVu(const Chuoi& tenDichVu);
    void setDonGia(double donGia);

    bool operator==(const DichVu& other) const noexcept;
    bool operator!=(const DichVu& other) const noexcept;

    virtual Chuoi sangCsv() const override;
    virtual void inRa(std::ostream& os) const override;
};
