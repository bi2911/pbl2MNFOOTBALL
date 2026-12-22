#pragma once

#include <iostream>

template <typename A, typename B>
class Cap
{
public:
    A dau;
    B cuoi;

    Cap() : dau(), cuoi() {}

    Cap(const A& a, const B& b) : dau(a), cuoi(b) {}

    Cap(const Cap& other) : dau(other.dau), cuoi(other.cuoi) {}

    Cap& operator=(const Cap& other)
    {
        if (this != &other)
        {
            dau = other.dau;
            cuoi = other.cuoi;
        }
        return *this;
    }

    bool operator==(const Cap& other) const
    {
        return dau == other.dau && cuoi == other.cuoi;
    }

    bool operator!=(const Cap& other) const
    {
        return !(*this == other);
    }

    bool operator<(const Cap& other) const
    {
        if (dau < other.dau) return true;
        if (other.dau < dau) return false;
        return cuoi < other.cuoi;
    }

    bool operator>(const Cap& other) const
    {
        return other < *this;
    }

    bool operator<=(const Cap& other) const
    {
        return !(other < *this);
    }

    bool operator>=(const Cap& other) const
    {
        return !(*this < other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Cap& cap)
    {
        os << "(" << cap.dau << ", " << cap.cuoi << ")";
        return os;
    }
};

template <typename A, typename B>
Cap<A, B> taoCap(const A& a, const B& b)
{
    return Cap<A, B>(a, b);
}
