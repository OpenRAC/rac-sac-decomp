/* crc32 -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a CRC-32 with a buffer; a null buffer gives the initial value. Pointers
 * are four bytes long here and the processor is little-endian, so the little-endian
 * four-bytes-at-a-time routine always does it; the tests and the byte loop are zlib's
 * own text and leave no code.
 *
 * Follows zlib 1.2.3 crc32.c, Copyright (C) 1995-2005 Mark Adler (zlib licence).
 */

typedef int ptrdiff_t;

#define Z_NULL 0

extern const unsigned long D_FE_00138F50[][256];      /* crc_table */
extern unsigned long func_FE_0C2060(unsigned long crc, const unsigned char *buf, unsigned len);
extern unsigned long func_FE_0C24B8(unsigned long crc, const unsigned char *buf, unsigned len);

#define DO1 crc = D_FE_00138F50[0][((int)crc ^ (*buf++)) & 0xff] ^ (crc >> 8)
#define DO8 DO1; DO1; DO1; DO1; DO1; DO1; DO1; DO1

unsigned long crc32(unsigned long crc, const unsigned char *buf, unsigned len)
{
    if (buf == Z_NULL) return 0UL;

    if (sizeof(void *) == sizeof(ptrdiff_t)) {
        unsigned int endian;

        endian = 1;
        if (*((unsigned char *)(&endian)))
            return func_FE_0C2060(crc, buf, len);
        else
            return func_FE_0C24B8(crc, buf, len);
    }
    crc = crc ^ 0xffffffffUL;
    while (len >= 8) {
        DO8;
        len -= 8;
    }
    if (len) do {
        DO1;
    } while (--len);
    return crc ^ 0xffffffffUL;
}
