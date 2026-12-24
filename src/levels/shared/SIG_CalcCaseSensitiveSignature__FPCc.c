/* SIG_CalcCaseSensitiveSignature__FPCc -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes a CRC-32 over a null-terminated string in which a slash counts as a
 * backslash, and returns its complement. Letters are not folded. Returns 0 for
 * a null pointer. A second cursor skips over a run of separators, but its
 * result is not used, so every separator enters the CRC.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_10F380.c.
 */

extern unsigned int g_signatureTable[];

#define IS_SEPARATOR(c) ((c) == '/' || (c) == '\\')

unsigned int SIG_CalcCaseSensitiveSignature__FPCc(const unsigned char *path)
{
    unsigned int crc;
    const unsigned char *p;
    const unsigned char *next;

    if (path == 0) {
        return 0;
    }
    crc = 0xFFFFFFFF;
    for (p = path; *p != 0; p++) {
        next = p;
        if (IS_SEPARATOR(*next)) {
            do {
                next++;
            } while (IS_SEPARATOR(*next));
        }
        if (*p != '/') {
            crc = (crc >> 8) ^ g_signatureTable[*p ^ (crc & 0xFF)];
        } else {
            crc = (crc >> 8) ^ g_signatureTable['\\' ^ (crc & 0xFF)];
        }
    }
    return ~crc;
}
