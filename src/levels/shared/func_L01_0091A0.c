/* func_L01_0091A0 -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On every second call projects a point along a direction scaled by a computed
 * speed and, when the move is accepted, updates the object's state.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_031760.c.
 */

struct Obj {
    char pad_00[0x1C];
    float f_1C;
    char pad_20[0x04];
    float f_24;
    char pad_28[0x08];
    unsigned char c_30;    /* 0x30 */
    unsigned char c_31;
};

struct Src {
    char pad_00[0x18];
    float f_18;
    float f_1C;
    float f_20;
};

extern float sqrtf(float x);

int func_L01_0092F0(struct Obj *o, float *p, float *v, void *out);
int func_L01_009440(struct Obj *o, float *v, struct Src *r);

int func_L01_0091A0(struct Obj *o, float *p, float *q, struct Src *r, void *out)
{
    float v[3];
    float s;

    o->c_30 = o->c_30 + 1;
    if (o->c_30 >= 2) {
        o->c_30 = 0;
        s = sqrtf(r->f_20 * 2.0f / r->f_1C);
        v[0] = p[0] + q[0] * (s * r->f_18);
        v[1] = p[1] + q[1] * (s * r->f_18);
        v[2] = p[2] + q[2] * (s * r->f_18);
        if (func_L01_0092F0(o, p, v, out) != 0) {
            if (func_L01_009440(o, v, r) != 0) {
                o->f_1C = r->f_18;
                o->f_24 = s * r->f_1C;
                o->c_31 = 2;
                return 3;
            }
            return 2;
        }
    }
    return 1;
}
