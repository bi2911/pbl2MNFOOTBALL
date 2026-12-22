#include "Validator.h"
#include <cctype>

bool Validator::laTrang(const Chuoi& s)
{
    for (int i = 0; i < s.doDai(); ++i)
    {
        if (!std::isspace(static_cast<unsigned char>(s[i])))
            return false;
    }
    return true;
}

bool Validator::hoTenHopLe(const Chuoi& hoTen)
{
    return !laTrang(hoTen) && !hoTen.chua(',');
}

bool Validator::soDienThoaiHopLe(const Chuoi& sdt)
{
    if (sdt.doDai() < 9 || sdt.doDai() > 15)
        return false;

    for (int i = 0; i < sdt.doDai(); ++i)
    {
        if (!std::isdigit(static_cast<unsigned char>(sdt[i])))
            return false;
    }
    return true;
}

bool Validator::emailHopLe(const Chuoi& email)
{
    if (laTrang(email) || email.chua(','))
        return false;

    int at = email.timKiem('@');
    if (at <= 0 || email.timKiem('@', at + 1) != -1)
        return false;

    int dot = email.timKiem('.', at + 1);
    return dot != -1 && dot > at + 1 && dot + 1 < email.doDai();
}
