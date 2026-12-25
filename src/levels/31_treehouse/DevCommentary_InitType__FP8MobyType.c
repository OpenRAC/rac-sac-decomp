/* DevCommentary_InitType__FP8MobyType -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the sine and cosine of the two angles by which a commentary marker's
 * bobbing and its turning advance at each update.
 */

typedef struct MobyType MobyType;

extern float D_L31_00248384;
extern float D_L31_00248388;
extern float D_L31_0024838C;
extern float D_L31_00248390;

extern float cosf(float x);
extern float sqrtf(float x);

/* Sine and cosine of an angle between -pi and pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

void DevCommentary_InitType__FP8MobyType(MobyType *type)
{
    SinCos(0.2f, &D_L31_00248384, &D_L31_00248388);
    SinCos(0.075f, &D_L31_0024838C, &D_L31_00248390);
}
