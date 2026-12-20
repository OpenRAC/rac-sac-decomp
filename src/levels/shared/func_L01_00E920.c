/* func_L01_00E920 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms a vector by the scaled 2x3 matrix stored in a static
 * transform block, writing the first, second and third results to out.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_005A60.c.
 */

typedef struct {
    char pad_000[0x54];
    float m[6];
    char pad_06C[0x294 - 0x6C];
    float f294;
    float f298;
} Obj;

extern Obj D_L01_002D5BA0;

void func_L01_00E920(float *out, float *v, float s)
{
    Obj *g = &D_L01_002D5BA0;
    float a = g->f294 * s;
    float b = g->f298 * s;
    float *t = g->m;
    float tx = t[3];
    float vx = v[0];
    float vy = v[1];
    float vz = v[2];
    float ty = t[4];
    float tz = t[5];

    out[0] = a * vx + b * tx;
    out[1] = a * vy + b * ty;
    out[2] = a * vz + b * tz;
}
