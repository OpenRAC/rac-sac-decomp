/* Tim2GetComment__FP18TIM2_PICTUREHEADER -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the comment block in a TIM2 picture's user space. The block must
 * carry the expected tag, and its size must differ from the offset where the
 * comment would start; otherwise there is no comment and the result is null.
 */

typedef struct TIM2_PICTUREHEADER {
    char pad_00[0x10];
} TIM2_PICTUREHEADER;

extern int *Tim2GetUserSpace__FP18TIM2_PICTUREHEADERPi(TIM2_PICTUREHEADER *p, int *extra);

void *Tim2GetComment__FP18TIM2_PICTUREHEADER(TIM2_PICTUREHEADER *p)
{
    int *space = Tim2GetUserSpace__FP18TIM2_PICTUREHEADERPi(p, 0);
    int offset;

    if (!space) {
        return 0;
    }
    if (space[0] != 0x745865) {
        return 0;
    }
    offset = space[2] + 0x10;
    if (space[1] != offset) {
        return (char *)space + offset;
    }
    return 0;
}
