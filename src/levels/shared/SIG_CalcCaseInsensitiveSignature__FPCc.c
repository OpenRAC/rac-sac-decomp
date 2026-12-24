/* SIG_CalcCaseInsensitiveSignature__FPCc -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes a CRC32 over a null-terminated string, with lower-case letters
 * folded to upper case and slashes turned into backslashes. Returns 0 for a
 * null pointer. A second cursor skips over a run of separators, but its result
 * is not used, so every separator enters the CRC.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_10F448.c.
 */

extern unsigned int g_signatureTable[];

unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const unsigned char *text)
{
    unsigned int crc;

    if (text == 0)
        return 0;
    crc = 0xFFFFFFFF;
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
