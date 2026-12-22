#pragma once

#include "ctdl/Chuoi.h"
#include "IKhoDuLieu.h"

class CsvKhoDuLieu : public IKhoDuLieu
{
private:
    Chuoi thuMuc;

    Chuoi duongDan(const char* tenFile) const;

public:
    explicit CsvKhoDuLieu(const Chuoi& thuMuc = "data");

    virtual DuLieu tai() const override;
    virtual bool   luu(const DuLieu& duLieu) override;
};
