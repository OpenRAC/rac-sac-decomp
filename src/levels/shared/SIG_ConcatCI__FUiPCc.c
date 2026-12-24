/* SIG_ConcatCI__FUiPCc -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Continues a CRC32 over a null-terminated string, with lower-case letters
 * folded to upper case and slashes turned into backslashes, and returns the
 * new value. A second cursor skips over a run of separators, but its result is
 * not used, so every separator enters the CRC.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0D4C70.c.
 */

extern unsigned int g_signatureTable[];

unsigned int SIG_ConcatCI__FUiPCc(unsigned int crc, const unsigned char *text)
{
    crc = ~crc;
    while (*text) {
        unsigned char ch;
        const unsigned char *next;

        next = text;
        if (*text == '/' || *text == '\\') {
            do {
                next++;
            } while (*next == '/' || *next == '\\');
        }
        ch = *text;
        if (ch >= 'a' && ch <= 'z')
            ch -= 'a' - 'A';
        if (ch == '/')
            ch = '\\';
        crc = (crc >> 8) ^ g_signatureTable[ch ^ (crc & 0xFF)];
        text++;
    }
    return ~crc;
}
