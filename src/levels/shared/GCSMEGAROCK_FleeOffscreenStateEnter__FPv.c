/* GCSMEGAROCK_FleeOffscreenStateEnter__FPv -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random flee heading and copies the speed and duration from the
 * configuration.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_102BB8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Cfg {
    char pad_00[0x24];
    float lo;
    float hi;
    float speed;
    char pad_30[4];
    float duration;
} Cfg;

typedef struct Obj {
    char pad_00[0xC];
    Vec3 dir;
    float speed;
    float phase;
    float duration;
    char pad_24[0x580];
    Cfg *cfg;           /* 0x5A4 */
    char pad_5A8[0x3C4];
    float spin;         /* 0x96C */
} Obj;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void Normalize(Vec3 *dst, Vec3 *src)
{
    float inv;

    inv = 1.0f / sqrtf(src->x * src->x + src->y * src->y + src->z * src->z);
    dst->x = inv * src->x;
    dst->y = inv * src->y;
    dst->z = inv * src->z;
}

void GCSMEGAROCK_FleeOffscreenStateEnter__FPv(Obj *o)
{
    Cfg *c;
    float a;
    float cs;
    float sn;
    Vec3 v;
    float lo;
    float span;

    c = o->cfg;
    lo = c->lo;
    span = c->hi - lo;
    a = lo + span * ((float)rand() * 4.656612873077393e-10f);
    a = a - floorf(a * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
    cs = cosf(a);
    sn = sqrtf(1.0f - cs * cs);
    if (a < 0.0f) {
        sn = -sn;
    }
    v.x = sn * 40.0f;
    v.y = cs * 40.0f;
    v.z = 20.0f;
    Normalize(&o->dir, &v);
    o->speed = c->speed;
    o->phase = 0.0f;
    o->duration = c->duration;
    o->spin = 0.0f;
}
