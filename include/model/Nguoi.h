#pragma once

#include "model/ThucThe.h"

class Nguoi : public ThucThe
{
protected:
    Chuoi hoTen;
    Chuoi soDienThoai;
    Chuoi email;

public:
    Nguoi() : ThucThe(0), hoTen(""), soDienThoai(""), email("") {}

    Nguoi(int id, const Chuoi& hoTen, const Chuoi& sdt, const Chuoi& email)
        : ThucThe(id), hoTen(hoTen), soDienThoai(sdt), email(email) {}

    virtual ~Nguoi() = default;

    const Chuoi& getHoTen() const noexcept { return hoTen; }
    const Chuoi& getSoDienThoai() const noexcept { return soDienThoai; }
    const Chuoi& getEmail() const noexcept { return email; }

    void setHoTen(const Chuoi& ht) { hoTen = ht; }
    void setSoDienThoai(const Chuoi& sdt) { soDienThoai = sdt; }
    void setEmail(const Chuoi& em) { email = em; }

    virtual void inRa(std::ostream& os) const override
    {
        os << "Nguoi(id=" << id << ", hoTen=" << hoTen << ", sdt=" << soDienThoai << ")";
    }
};

