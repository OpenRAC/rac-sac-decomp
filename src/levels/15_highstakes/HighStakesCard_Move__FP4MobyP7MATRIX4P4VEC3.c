/* HighStakesCard_Move__FP4MobyP7MATRIX4P4VEC3 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a 4x4 matrix into the card's matrix, its third row first, then
 * stores a three-float vector into the card's data block.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1A6C30.c.
 */

typedef struct {
    char pad_00[0x58];
    char *data;
} CardObj;

void HighStakesCard_Move__FP4MobyP7MATRIX4P4VEC3(char *moby, const float *src, const float *vec)
{
    float *m = (float *)moby;
    char *d = ((CardObj *)moby)->data;
    float *p = (float *)(d + 0xC);

    m[8] = src[8];
    m[9] = src[9];
    m[10] = src[10];
    m[11] = src[11];
    m[0] = src[0];
    m[1] = src[1];
    m[2] = src[2];
    m[3] = src[3];
    m[4] = src[4];
    m[5] = src[5];
    m[6] = src[6];
    m[7] = src[7];
    m[12] = src[12];
    m[13] = src[13];
    m[14] = src[14];
    m[15] = src[15];
    p[0] = vec[0];
    p[1] = vec[1];
    p[2] = vec[2];
}
