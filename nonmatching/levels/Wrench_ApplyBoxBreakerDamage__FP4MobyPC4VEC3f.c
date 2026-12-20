/* Wrench_ApplyBoxBreakerDamage__FP4MobyPC4VEC3f -- 420 bytes. LEVEL3.REL 0x12CE38 (5 placements).
 *
 * Not a match under AGENTS.md. Profile rac5-gnu-ee-trial:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias or copy, dummy local: 'one = 1.0f' local
 * used as a constant and alias 'p = o->pos' used for only some component
 * reads while d[0] reads o->pos[0] directly. Without it: first difference
 * at body byte 0x20: a different callee-saved register and frame slot are
 * used (the frame size matches).
 *
 * Finds the mobys near a point and, for each one that has a handler, calls
 * the handler with the unit direction from the moby towards the point.
 *
 * Adapted from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1CA3D0.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct Obj Obj;
typedef struct { char pad0[0x20]; int (*fn)(Obj *, int, int, float *, float, float *, void *); } Cls;
struct Obj { char pad0[0x30]; float pos[3]; char pad3C[4]; Cls *cls; };
extern float sqrtf(float);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Obj **out, int max, float *pos, float r, int a, int b, int mask, int cat);

void Wrench_ApplyBoxBreakerDamage__FP4MobyPC4VEC3f(void *src, float *pos, float r)
{
    Obj *objs[32];
    float d[3];
    int n;
    int i;
    Obj *o;
    float len2;
    float inv;
    float one;
    float *p;

    one = 1.0f;
    n = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(objs, 0x20, pos, r * 9.0f + one, 0x129, 0x101, 0x30, 1);
    for (i = 0; i < n; i++) {
        o = objs[i];
        if (o->cls != 0 && o->cls->fn != 0) {
            p = o->pos;
            d[0] = pos[0] - o->pos[0];
            d[1] = pos[1] - p[1];
            d[2] = pos[2] - p[2];
            len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
            if (!(len2 < 9.5367431640625e-7f)) {
                inv = one / sqrtf(len2);
                d[0] *= inv;
                d[1] *= inv;
                d[2] *= inv;
            }
            o->cls->fn(o, 0, 2, o->pos, 0.0f, d, src);
        }
    }
}
