/* CAMDRIVER_CalcGoalBasisMatrix__FP7MATRIX3 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the look-at vector for a camera matrix from the camera goal
 * data and copies the result into the matrix translation slot.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_003460.c
 * (call shape only; the goal data block is addressed from a global).
 */

extern char D_L01_002D5BF4[];
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(float *a, float *b, const float *c,
                        const float *d, const float *e);

void CAMDRIVER_CalcGoalBasisMatrix__FP7MATRIX3(char *matrix)
{
    char *base = D_L01_002D5BF4;
    char *goal = base - 0x10;
    float *dst;

    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22((float *)matrix, (float *)(matrix + 0x18),
                                          (const float *)goal, (const float *)(base + 0x18),
                                          (const float *)base);
    dst = (float *)(matrix + 0x0c);
    dst[0] = ((float *)goal)[0];
    dst[1] = ((float *)goal)[1];
    dst[2] = ((float *)goal)[2];
}
