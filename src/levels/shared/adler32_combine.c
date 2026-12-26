/* adler32_combine -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Combines the Adler-32 checksums of two consecutive blocks, given the length
 * of the second one.
 * Follows zlib 1.2.3 adler32.c, Copyright (C) 1995-2004 Mark Adler (zlib licence).
 */

typedef unsigned long uLong;
typedef long z_off_t;

uLong adler32_combine(uLong adler1, uLong adler2, z_off_t len2)
{
    unsigned long sum1;
    unsigned long sum2;
    unsigned rem;

    /* the derivation of this formula is left as an exercise for the reader */
    rem = (unsigned)(len2 % 65521UL /* largest prime smaller than 65536 */);
    sum1 = adler1 & 0xffff;
    sum2 = rem * sum1;
    sum2 %= 65521UL /* largest prime smaller than 65536 */;
    sum1 += (adler2 & 0xffff) + 65521UL /* largest prime smaller than 65536 */ - 1;
    sum2 += ((adler1 >> 16) & 0xffff) + ((adler2 >> 16) & 0xffff) + 65521UL /* largest prime smaller than 65536 */ - rem;
    if (sum1 > 65521UL /* largest prime smaller than 65536 */) sum1 -= 65521UL /* largest prime smaller than 65536 */;
    if (sum1 > 65521UL /* largest prime smaller than 65536 */) sum1 -= 65521UL /* largest prime smaller than 65536 */;
    if (sum2 > (65521UL /* largest prime smaller than 65536 */ << 1)) sum2 -= (65521UL /* largest prime smaller than 65536 */ << 1);
    if (sum2 > 65521UL /* largest prime smaller than 65536 */) sum2 -= 65521UL /* largest prime smaller than 65536 */;
    return sum1 | (sum2 << 16);
}
