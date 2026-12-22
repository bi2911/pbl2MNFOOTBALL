#pragma once

#include "model/ThucThe.h"
#include "ctdl/Chuoi.h"

class SanBong : public ThucThe
{
protected:
    Chuoi tenSan;
    bool trangThai;

public:
    SanBong(int id, const Chuoi& tenSan, bool trangThai = true);

    virtual ~SanBong() override = default;

    const Chuoi& getTenSan() const noexcept;
    bool getTrangThai() const noexcept;

    void setTenSan(const Chuoi& tenSan);
    void setTrangThai(bool trangThai) noexcept;

    virtual int getSoNguoi() const = 0;
    virtual double getHeSoGia() const = 0;
    virtual SanBong* saoChep() const = 0;

    Chuoi getLoaiSan() const;

    virtual Chuoi sangCsv() const override;
    virtual void inRa(std::ostream& os) const override;
};
