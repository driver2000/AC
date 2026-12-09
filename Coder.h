#ifndef CODER_H
#define CODER_H

#include<cstdint>
#include<cstddef>

// Codificatore aritmetico a interi (Witten-Neal-Cleary) con registri a 48 bit
const int      AC_BITS    = 48;
const uint64_t AC_TOP     = (1ULL << AC_BITS) - 1;
const uint64_t AC_HALF    = 1ULL << (AC_BITS - 1);
const uint64_t AC_QUARTER = 1ULL << (AC_BITS - 2);

// CRC32 (IEEE), concatenabile: crc32(b,nb,crc32(a,na))
inline uint32_t crc32(const char* d, size_t n, uint32_t crc = 0)
{
    crc = ~crc;
    for (size_t i = 0; i < n; ++i)
    {
        crc ^= (unsigned char)d[i];
        for (int k = 0; k < 8; ++k) crc = (crc >> 1) ^ (0xEDB88320u & -(crc & 1));
    }
    return ~crc;
}

#endif //CODER_H
