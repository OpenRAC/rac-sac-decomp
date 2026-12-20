/* func_L01_00B538 -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a scaled setup call for a pair of points, then writes the
 * normalized difference of the two points into the output vector.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0025C8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} V3;

typedef struct {
    char pad0[0x54];
    char sub[0x24];
    float f78;
    char pad7C[0x10];
    float f8C;
    char pad90[0x40];
    float fD0;
} G;

extern char D_L01_002D5BF4[];
extern void func_L01_00AD50(V3 *dst, char *sub, V3 *src, float p, float q, float r, float s);
extern float sqrtf(float x);

void func_L01_00B538(V3 *a, V3 *out, V3 *b, float p, float q, float s)
{
    char *sub = D_L01_002D5BF4;
    G *g = (G *)(sub - 0x54);
    V3 d;
    float len;
    float inv;
    float t = s / g->fD0;

    func_L01_00AD50(a, sub, b, p, q, g->f78 * t, (g->f8C - 0.30000001192092896f) * t);
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    inv = 1.0f / len;
    out->x = inv * d.x;
    out->y = inv * d.y;
    out->z = inv * d.z;
}
