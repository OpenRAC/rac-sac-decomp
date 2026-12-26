/* Ascii2Sjis__14MemCardManagerUc -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps one ASCII byte to its two-byte code: punctuation goes through a
 * lookup table, digits and letters through a base/first range table;
 * unsupported bytes report through the debug log and return zero.
 *
 * As in the retail code, the digits branch sets the range to zero although it
 * already is zero.
 *
 * Adapted from rac5-sm-decomp src/boot/Ascii2Sjis__FUc.c.
 */

extern unsigned short D_FE_000F6668[][2];   /* code of each punctuation byte */
extern unsigned short D_FE_000F6658[][2];   /* first code and first byte of each range */
extern char D_FE_0011B0B0[];

extern void Printf__6ApeLogPCce(char *fmt, ...);

unsigned short Ascii2Sjis__14MemCardManagerUc(unsigned char character)
{
    unsigned short code = 0;
    unsigned char range = 0;
    unsigned char gap = 0;

    if (character >= 0x20 && character <= 0x2F) {
        gap = 1;
    } else if (character >= 0x30 && character <= 0x39) {
        range = 0;
    } else if (character >= 0x3A && character <= 0x40) {
        gap = 11;
    } else if (character >= 0x41 && character <= 0x5A) {
        range = 1;
    } else if (character >= 0x5B && character <= 0x60) {
        gap = 37;
    } else if (character >= 0x61 && character <= 0x7A) {
        range = 2;
    } else if (character >= 0x7B && character <= 0x7E) {
        gap = 63;
    } else {
        Printf__6ApeLogPCce(D_FE_0011B0B0, character);
        return code;
    }

    if (gap != 0) {
        code = D_FE_000F6668[character - 0x1F - gap][0];
    } else {
        code = D_FE_000F6658[range][0] + character - D_FE_000F6658[range][1];
    }
    return code;
}
