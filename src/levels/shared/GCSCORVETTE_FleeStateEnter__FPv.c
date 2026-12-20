/* GCSCORVETTE_FleeStateEnter__FPv -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts fleeing in a random heading within the configured angle range, sets
 * the flee timings, switches the active turrets and clears the spin.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1076B0.c.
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
    float f_2C;
    char pad_30[4];
    float f_34;
} Cfg;

typedef struct Obj {
    char pad_00[0xC];
    Vec3 dir;
    float t_18;
    float w_1C;
    float t_20;
    char pad_24[0x40C];
    Cfg *cfg;
    char pad_434[0x198];
    float spin;
} Obj;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(Obj *o, int a, float f0, float f1);

static __inline__ void Normalize(Vec3 *dst, Vec3 *src)
{
    float inv;

    inv = 1.0f / sqrtf(src->x * src->x + src->y * src->y + src->z * src->z);
    dst->x = inv * src->x;
    dst->y = inv * src->y;
    dst->z = inv * src->z;
}

void GCSCORVETTE_FleeStateEnter__FPv(Obj *o)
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
    o->t_18 = c->f_2C;
    o->w_1C = 0.0f;
    o->t_20 = c->f_34;
    GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(o, 0x3C, 0.0f, 1.0f);
    o->spin = 0.0f;
}
