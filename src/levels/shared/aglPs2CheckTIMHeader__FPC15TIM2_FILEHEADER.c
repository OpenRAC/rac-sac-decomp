/* aglPs2CheckTIMHeader__FPC15TIM2_FILEHEADER -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks a TIM2 file header, prints what is wrong with it and returns the number of
 * errors.
 */

typedef struct {
    unsigned char FileId[4];        /* 0x00 */
    unsigned char FormatVersion;    /* 0x04 */
    unsigned char FormatId;         /* 0x05 */
    unsigned short Pictures;        /* 0x06 */
} TIM2_FILEHEADER;

extern char D_FE_0012B950[];
extern char D_FE_0012B998[];
extern char D_FE_0012BA08[];
extern char D_FE_0012BA40[];
extern char D_FE_0012BA98[];
extern int printf(const char *fmt, ...);

int aglPs2CheckTIMHeader__FPC15TIM2_FILEHEADER(const TIM2_FILEHEADER *header)
{
    int errors = 0;

    if (header->FileId[0] != 'T' && header->FileId[1] != 'I' && header->FileId[2] != 'M' && header->FileId[3] != '2'
        && header->FileId[0] != 'C' && header->FileId[1] != 'L' && header->FileId[2] != 'T') {
        printf(D_FE_0012B950, header->FileId[0], header->FileId[1], header->FileId[2], header->FileId[3]);
        errors++;
    }
    if (header->FormatVersion == 3) {
        if (header->FormatId != 0) {
            printf(D_FE_0012B998, header->FormatId);
            errors++;
        }
    } else if (header->FormatVersion == 4) {
        if (header->FormatId >= 2) {
            printf(D_FE_0012BA08, header->FormatId);
            errors++;
        }
    } else {
        printf(D_FE_0012BA40, header->FormatVersion);
        errors++;
    }
    if (header->Pictures == 0) {
        printf(D_FE_0012BA98, header->Pictures);
        errors++;
    }
    return errors;
}
