/* crc32_combine -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Combines the CRC-32 values of two blocks into the one of the joined block.
 *
 * Follows zlib 1.2.3 crc32.c, Copyright (C) 1995-2005 Mark Adler (zlib licence).
 */

#define GF2_DIM 32      /* dimension of GF(2) vectors (length of CRC) */

extern unsigned long func_FE_0C2968(unsigned long *mat, unsigned long vec);
extern void func_FE_0C29A0(unsigned long *square, unsigned long *mat);

unsigned long crc32_combine(unsigned long crc1, unsigned long crc2, long len2)
{
    int n;
    unsigned long row;
    unsigned long even[GF2_DIM];    /* even-power-of-two zeros operator */
    unsigned long odd[GF2_DIM];     /* odd-power-of-two zeros operator */

    /* degenerate case */
    if (len2 == 0)
        return crc1;

    /* put operator for one zero bit in odd */
    odd[0] = 0xedb88320L;           /* CRC-32 polynomial */
    row = 1;
    for (n = 1; n < GF2_DIM; n++) {
        odd[n] = row;
        row <<= 1;
    }

    /* put operator for two zero bits in even */
    func_FE_0C29A0(even, odd);

    /* put operator for four zero bits in odd */
    func_FE_0C29A0(odd, even);

    /* apply len2 zeros to crc1 (first square will put the operator for one
       zero byte, eight zero bits, in even) */
    do {
        /* apply zeros operator for this bit of len2 */
        func_FE_0C29A0(even, odd);
        if (len2 & 1)
            crc1 = func_FE_0C2968(even, crc1);
        len2 >>= 1;

        /* if no more bits set, then done */
        if (len2 == 0)
            break;

        /* another iteration of the loop with odd and even swapped */
        func_FE_0C29A0(odd, even);
        if (len2 & 1)
            crc1 = func_FE_0C2968(odd, crc1);
        len2 >>= 1;

        /* if no more bits set, then done */
    } while (len2 != 0);

    /* return combined crc */
    crc1 ^= crc2;
    return crc1;
}
