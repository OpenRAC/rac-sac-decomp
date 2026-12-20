/* GCSTRAWLER_FleeOffscreenStateEnter__FPv -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random flee heading, copies the speed and duration from the
 * configuration, and restarts the turret animation state.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10F550.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    float lo;           /* 0x20 */
    float hi;           /* 0x24 */
    float speed;        /* 0x28 */
    char pad_2C[4];
    float duration;     /* 0x30 */
    char pad_34[0x28];
    char turret[4];     /* 0x5C */
} Cfg;

typedef struct {
    char pad_00[0xC];
    Vec3 dir;           /* 0x0C */
    float speed;        /* 0x18 */
    float phase;        /* 0x1C */
    float duration;     /* 0x20 */
    char pad_24[0x290];
    char turretState[4]; /* 0x2B4 */
    char pad_2B8[0x8C];
    Cfg *cfg;           /* 0x344 */
    char pad_348[0x130];
    float spin;         /* 0x478 */
} Obj;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(void *t, void *c, int b);

static __inline__ void Normalize(Vec3 *dst, Vec3 *src)
{
    float inv;

    inv = 1.0f / sqrtf(src->x * src->x + src->y * src->y + src->z * src->z);
    dst->x = inv * src->x;
    dst->y = inv * src->y;
    dst->z = inv * src->z;
}

void GCSTRAWLER_FleeOffscreenStateEnter__FPv(Obj *o)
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
    GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(o->turretState, o->cfg->turret, 1);
    o->spin = 0.0f;
}
