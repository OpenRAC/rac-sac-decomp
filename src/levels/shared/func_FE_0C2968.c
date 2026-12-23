/* func_FE_0C2968 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a GF(2) matrix, one word per column, by a bit vector.
 *
 * Follows gf2_matrix_times of zlib 1.2.3 crc32.c, Copyright (C) 1995-2005 Mark
 * Adler (zlib licence).
 */

unsigned long func_FE_0C2968(unsigned long *mat, unsigned long vec)
{
    unsigned long sum;

    sum = 0;
    while (vec) {
        if (vec & 1)
            sum ^= *mat;
        vec >>= 1;
        mat++;
    }
    return sum;
}
