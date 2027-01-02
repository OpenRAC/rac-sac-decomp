/* func_L03_136AD0 -- 280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Resets motion fields from a clamped scaled value and advances a segment when a query succeeds.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0588A8.c.
 */
typedef struct Vec3 { float x, y, z; } Vec3;

typedef struct Seg {
    int i;
    float f;
} Seg;

typedef struct Obj {
    char pad0[0x30];
    float pos[3];          /* 0x30 */
    char pad1[0xCFC - 0x3C];
    int seg_i;             /* 0xCFC */
    float seg_f;           /* 0xD00 */
    float r0;              /* 0xD04 */
    float r1;              /* 0xD08 */
    Vec3 vD0C;             /* 0xD0C */
    char pad2[0xD2C - 0xD18];
    float fD2C;            /* 0xD2C */
    float fD30;            /* 0xD30 */
    char pad3[0xD38 - 0xD34];
    int wD38;              /* 0xD38 */
    char pad4[0xD48 - 0xD3C];
    float fD48;            /* 0xD48 */
} Obj;

static inline void Zero3(Vec3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

extern int GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(void *, void *, float *, int *, float *, int, int);
extern float func_L03_135238(void *, int, float);

void func_L03_136AD0(Obj *obj, void *arg, float t)
{
    float buf[4];
    Seg seg;
    float a, b;
    float r;

    t = t * 0.6f;
    a = 4.0f * (1.0f / 25.0f) - t;
    t = t + 4.0f * (1.0f / 25.0f);
    t = t + __builtin_fabsf(a);
    b = 16.0f * (1.0f / 25.0f) - t;
    t = t + 16.0f * (1.0f / 25.0f);
    t = t - __builtin_fabsf(b);
    t = t * 0.25f;
    obj->fD48 = t;
    obj->wD38 = 7;
    obj->fD2C = 2.0f * (1.0f / 25.0f);
    obj->fD30 = 5.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
    Zero3(&obj->vD0C);
    seg.f = obj->seg_f;
    seg.i = obj->seg_i;
    if (GU_ClosestPointOnPathToPoint__FP4VEC3PC5CurvePC4VEC3PiPfT2PCf(buf, arg, obj->pos, &seg.i, &seg.f, 0, 0) != 0) {
        r = func_L03_135238(arg, seg.i, 0.0f);
        obj->seg_i = seg.i;
        obj->seg_f = seg.f;
        obj->r0 = r;
        obj->r1 = r + seg.f;
    }
}
