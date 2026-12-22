#pragma once

#include "ctdl/Chuoi.h"
#include "ctdl/Cap.h"

// Ham bam mac dinh: ep kieu khoa ve so nguyen khong am de chia lay du (% soThung)
template <typename K>
struct HamBam
{
    unsigned int operator()(const K& khoa) const
    {
        return static_cast<unsigned int>(khoa);
    }
};

// Ham bam cho kieu int: lay gia tri khong am (phuong phap chia lay du)
template <>
struct HamBam<int>
{
    unsigned int operator()(int khoa) const
    {
        long long x = khoa;
        return static_cast<unsigned int>(x >= 0 ? x : -x);
    }
};

// Ham bam cho kieu long long: lay gia tri khong am
template <>
struct HamBam<long long>
{
    unsigned int operator()(long long khoa) const
    {
        unsigned long long x = (khoa >= 0)
            ? static_cast<unsigned long long>(khoa)
            : static_cast<unsigned long long>(-(khoa + 1)) + 1ULL;
        return static_cast<unsigned int>(x);
    }
};

// Ham bam cho Chuoi: goi phuong thuc bam() da thuc co so 31
template <>
struct HamBam<Chuoi>
{
    unsigned int operator()(const Chuoi& s) const
    {
        return s.bam();
    }
};

// Ham bam cho Cap<A, B>: ket hop ma bam cua hai phan tu theo co so 31
template <typename A, typename B>
struct HamBam<Cap<A, B>>
{
    unsigned int operator()(const Cap<A, B>& cap) const
    {
        unsigned int h1 = HamBam<A>()(cap.dau);
        unsigned int h2 = HamBam<B>()(cap.cuoi);
        return h1 * 31u + h2;
    }
};
