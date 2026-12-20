/* AsciiString2Sjis__14MemCardManagerPCcPUs -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/AsciiString2Sjis__FPUcPUs.c (commit 3470a58cb).
 */

/* Converts each byte of a NUL-terminated ASCII string with Ascii2Sjis__14MemCardManagerUc,
 * stores the 16-bit result byte-swapped into the halfword output, then
 * writes a zero terminator after the last converted character.
 */
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern unsigned short Ascii2Sjis__14MemCardManagerUc(unsigned char character);

void AsciiString2Sjis__14MemCardManagerPCcPUs(unsigned char *src, unsigned short *dst) {
    int i = 0;
    int length = Strlen__9ApeStringPCc((const char *)src);

    for (; i < length; i++) {
        unsigned short code = Ascii2Sjis__14MemCardManagerUc(src[i]);
        int low = code & 0xFF;
        int high = (code >> 8) & 0xFF;
        dst[i] = high | (low << 8);
    }
    dst[i] = 0;
}
