#pragma once

#include "ctdl/Chuoi.h"
#include <iostream>

class ThucThe
{
protected:
    int id;

public:
    explicit ThucThe(int id = 0) : id(id) {}

    virtual ~ThucThe() = default;

    int getId() const noexcept { return id; }
    void setId(int newId) noexcept { id = newId; }

    virtual Chuoi sangCsv() const = 0;

    virtual void inRa(std::ostream& os) const
    {
        os << "ThucThe(id=" << id << ")";
    }

    friend std::ostream& operator<<(std::ostream& os, const ThucThe& tt)
    {
        tt.inRa(os);
        return os;
    }
};

