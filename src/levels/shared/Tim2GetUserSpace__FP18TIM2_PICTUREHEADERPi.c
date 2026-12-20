/* Tim2GetUserSpace__FP18TIM2_PICTUREHEADERPi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the user-data area that follows a TIM2 picture header: the offset to
 * it comes from a signed byte table indexed by the header. When the header
 * count matches that offset the result is null. Otherwise the area pointer
 * is returned and, when an output is given, it receives the stored value
 * (or the count difference when no marker is present).
 */

typedef struct TIM2_PICTUREHEADER {
    char pad_00[0x0C];
    unsigned short count;       /* 0x0C */
    char pad_0E[0x03];
    unsigned char tableIndex;   /* 0x11 */
} TIM2_PICTUREHEADER;

extern signed char D_FE_0012BBE0[];

void *Tim2GetUserSpace__FP18TIM2_PICTUREHEADERPi(TIM2_PICTUREHEADER *hdr, int *out)
{
    int rel;
    char *area;

    rel = D_FE_0012BBE0[hdr->tableIndex];
    if (hdr->count == rel) {
        if (out != 0) {
            *out = 0;
        }
        return 0;
    }
    area = (char *)hdr + rel;
    if (out != 0) {
        if (*(int *)area != 0x00745865) {
            *out = hdr->count - rel;
        } else {
            *out = *(int *)(area + 4);
        }
    }
    return area;
}
