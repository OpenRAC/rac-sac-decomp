/* Tim2GetUserData__FP18TIM2_PICTUREHEADERPi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the user data of a TIM2 picture. When the user space starts with an
 * extended header, its size field is reported and the header is skipped.
 */

typedef struct TIM2_PICTUREHEADER TIM2_PICTUREHEADER;

typedef struct TIM2_EXHEADER {
    int id;                     /* 0x00 "eXt" */
    int userSpaceSize;          /* 0x04 */
    int userDataSize;           /* 0x08 */
    int field_0C;               /* 0x0C */
} TIM2_EXHEADER;

extern void *Tim2GetUserSpace__FP18TIM2_PICTUREHEADERPi(TIM2_PICTUREHEADER *picture, int *size);

void *Tim2GetUserData__FP18TIM2_PICTUREHEADERPi(TIM2_PICTUREHEADER *picture, int *size)
{
    TIM2_EXHEADER *header = Tim2GetUserSpace__FP18TIM2_PICTUREHEADERPi(picture, size);

    if (header == 0) {
        return 0;
    }
    if (header->id != 0x00745865) {
        return header;
    }
    if (size != 0) {
        *size = header->userDataSize;
    }
    return header + 1;
}
