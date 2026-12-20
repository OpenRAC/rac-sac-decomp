/* func_L03_139078 -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fetches two sample points for the object, stores their unit direction, and
 * copies three frame components alongside it.
 *
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_05A2F8.c.
 */

struct B {
    char pad_00[0x10];
    int w_10;
};

extern float sqrtf(float x);
extern void func_L03_1353A8(float *l, struct B *b);
extern int func_L03_135270(float *out, float f, float g, int a, float h, int b);

void func_L03_139078(float *out, struct B *b)
{
    float l[8];
    float p[4];
    float q[4];
    float d[3];
    float len2;
    float len;
    float inv;

    func_L03_1353A8(l, b);
    if (func_L03_135270(p, 0.0f, 0.0f, 0, 0.0f, b->w_10)) {
        if (func_L03_135270(q, l[0], 0.0f, 0, 0.0f, b->w_10)) {
            d[0] = q[0] - p[0];
            d[1] = q[1] - p[1];
            d[2] = q[2] - p[2];
            len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
            if (!(len2 < 9.5367431640625e-07f)) {
                len = sqrtf(len2);
                inv = 1.0f / len;
                out[0] = inv * d[0];
                out[1] = inv * d[1];
                out[2] = inv * d[2];
            }
        }
    }
    out[3] = l[1];
    out[4] = l[2];
    out[5] = l[4];
}
