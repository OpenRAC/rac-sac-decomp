/* JackChaseBomb_UpdateRotation__FP4Mobyf -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives the sine of an angle from its cosine and rotates the bomb's two
 * vector pairs about the X axis by that angle.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1F51B0.c.
 */

extern float cosf(float x);
extern float sqrtf(float x);
extern void LeftMulRotateAxisXInternal__FP4VEC3T0PC4VEC3T2ff(void *a, void *b, const void *c, void *d, float e, float f);

void JackChaseBomb_UpdateRotation__FP4Mobyf(char *moby, float x)
{
    char *a = moby + 0x10;
    char *b = moby + 0x20;
    float c;
    float s;

    c = cosf(x);
    s = sqrtf(1.0f - c * c);
    if (x < 0.0f) {
        s = -s;
    }
    LeftMulRotateAxisXInternal__FP4VEC3T0PC4VEC3T2ff(a, b, a, b, s, c);
}
