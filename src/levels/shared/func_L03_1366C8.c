/* func_L03_1366C8 -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Optionally draws a debug sphere, gathers nearby objects and runs their class
 * callback with a position record and a direction record.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0584D8.c.
 */

struct Cls {
    char pad_00[0x20];
    void (*cb)(void *o, float f12, int a1, int a2, float *pos, float *dir, int t1);
    char pad_24[0xC];
    int id_30;
};

struct Obj {
    char pad_00[0x40];
    struct Cls *cls;
};

extern unsigned char g_grindrail_draw_rail;
extern void DEBUGDRAW_DrawSphere__FPC4VEC3fUi(const float *pos, float r, unsigned int color);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(void *buf, int n, const float *pos, float r, int a3, int t0, int t1, int t2);

static __inline__ void init4(float *v, float *src, float w)
{
    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = w;
}

void func_L03_1366C8(float *pos, int a1, int a2, float *dir, int t0, int t1, float f12, float f13)
{
    struct Obj *list[16];
    float p[4];
    float d[4];
    struct Obj **pp;
    struct Obj **end;
    struct Obj *o;
    struct Cls *c;

    if (g_grindrail_draw_rail) {
        DEBUGDRAW_DrawSphere__FPC4VEC3fUi(pos, f12, t1 != 0 ? 0xFF00007F : 0xFF0000FF);
    }
    end = list + MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(list, 16, pos, f12, 0x169, 0x101, 0xAE3E, 1);
    init4(p, pos, 1.0f);
    init4(d, dir, 0.0f);
    for (pp = list; pp != end; pp++) {
        o = *pp;
        c = o->cls;
        if (t1 == 0 || c->id_30 == t1) {
            c->cb(o, f13, a1, a2, p, d, t0);
        }
    }
}
