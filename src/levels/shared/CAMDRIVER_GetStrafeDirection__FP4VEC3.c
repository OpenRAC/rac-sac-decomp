/* CAMDRIVER_GetStrafeDirection__FP4VEC3 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a direction built from a cosine/sine pair of the camera angle and
 * two stored basis rows of the camera driver.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_00D5C8.c.
 */

typedef struct {
    char pad0[0x54];
    float m[9];
    char pad78[0x14C - 0x78];
    float angle;
} G;

extern G D_L01_002D5BA0;
extern float cosf(float x);
extern float sqrtf(float x);

void CAMDRIVER_GetStrafeDirection__FP4VEC3(float *out)
{
    G *g = &D_L01_002D5BA0;
    float *m = g->m;
    float x = g->angle;
    float c = cosf(x);
    float s = sqrtf(1.0f - c * c);
    if (x < 0.0f)
        s = -s;
    out[0] = -c * m[0] - s * m[6];
    out[1] = -c * m[1] - s * m[7];
    out[2] = -c * m[2] - s * m[8];
}
