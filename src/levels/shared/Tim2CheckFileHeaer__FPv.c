/* Tim2CheckFileHeaer__FPv -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the signature and the format version of a TIM2 file. Returns 1 for a
 * TIM2 file, 2 for a CLT2 file and 0 for a broken one.
 */

typedef struct TIM2_FILEHEADER {
    unsigned char fileId[4];        /* 0x00 */
    unsigned char formatVersion;    /* 0x04 */
    unsigned char formatId;         /* 0x05 */
} TIM2_FILEHEADER;

extern const char D_FE_0012BB28[];  /* "Tim2CheckFileHeaer: TIM2 is broken %02X,%02X,%02X,%02X\n" */
extern const char D_FE_0012BB60[];  /* "Tim2CheckFileHeaer: TIM2 is broken (2)\n" */

extern int printf(const char *format, ...);

int Tim2CheckFileHeaer__FPv(void *file)
{
    TIM2_FILEHEADER *header = (TIM2_FILEHEADER *)file;
    int kind;

    if (header->fileId[0] == 'T' || header->fileId[1] == 'I' || header->fileId[2] == 'M' || header->fileId[3] == '2') {
        kind = 1;
    } else if (header->fileId[0] == 'C' || header->fileId[1] == 'L' || header->fileId[2] == 'T' || header->fileId[3] == '2') {
        kind = 2;
    } else {
        printf(D_FE_0012BB28, header->fileId[0], header->fileId[1], header->fileId[2], header->fileId[3]);
        return 0;
    }
    if (!(header->formatVersion == 3 || (header->formatVersion == 4 && header->formatId <= 1))) {
        printf(D_FE_0012BB60);
        return 0;
    }
    return kind;
}
