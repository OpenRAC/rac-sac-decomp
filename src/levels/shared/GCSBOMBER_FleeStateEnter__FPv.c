/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/15_giant_clank_metalis/LEVEL_15_102BB8.c
 */

/* LEVEL_15 and LEVEL_21:0x102BB8 initialize the launch heading and timing.
 * The state-2 entry uses the configuration pointer at object offset 0x23C.
 * The complete 448-byte body links exactly at both placements under
 * gnu-ee-trial-divpad. The default profile emits 432 bytes, first
 * differing at +0x04. Complete USA module qualification is pending.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Cfg {
    char pad_00[0x1c];
    float lo;
    float hi;
    float speed;
    char pad_30[4];
    float duration;
} Cfg;

typedef struct Obj {
    char pad_00[0x8];
    Vec3 dir;
    float speed;
    float phase;
    float duration;
    char pad_20[0x21c];
    Cfg *cfg;
    char pad_cfg[0x214];
    float spin;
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

void GCSBOMBER_FleeStateEnter__FPv(Obj *o)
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
