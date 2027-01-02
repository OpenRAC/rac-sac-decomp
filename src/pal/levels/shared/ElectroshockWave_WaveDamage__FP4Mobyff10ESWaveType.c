/* ElectroshockWave_WaveDamage__FP4Mobyff10ESWaveType -- 764 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Finds the mobys inside the ring-shaped cylinder around the wave and, for
 * each one that has a handler, spawns a flame or poison effect on it
 * depending on the wave type. As in the retail code, the direction from the
 * wave to each moby is computed and normalized but never read.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16C298.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyClass {
    char pad_00[0x20];
    void *f_20;         /* 0x20 */
} MobyClass;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 up;            /* 0x10 */
    float pad_1C;
    char pad_20[0x10];
    VEC3 pos;           /* 0x30 */
    float pad_3C;
    MobyClass *cls;     /* 0x40 */
} Moby;

typedef struct WaveEffect {
    int pad_00;
    float f_04;         /* 0x04 */
    int pad_08;
    int f_0C;           /* 0x0C */
} WaveEffect;

typedef struct FlameConfig {
    int f_00;
    float f_04;
    unsigned int f_08;
} FlameConfig;

typedef struct PoisonConfig {
    int f_00;
    float f_04;
    int f_08;
    int f_0C;
    int f_10;
} PoisonConfig;

extern WaveEffect D_L03_002DFA78[];
extern char G_mobyFlameDefaultEffect[];

extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, VEC3 *pos, float radius, int a, int b, int c, int d);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, FlameConfig *cfg, float f, unsigned int a, void *player, int strength,
    int flag, void *effect, VEC3 *pos);
extern void MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(Moby *moby, PoisonConfig *cfg);

static __inline__ void ScaleAdd3(VEC3 *dst, const VEC3 *a, const VEC3 *b, float s)
{
    dst->x = a->x + b->x * s;
    dst->y = a->y + b->y * s;
    dst->z = a->z + b->z * s;
}

static __inline__ void Sub3(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void Normalize3(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(len2 < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(len2);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ unsigned char InRing(const VEC3 *center, const VEC3 *pos, float rOuter, float rInner, float height)
{
    float dx = center->x - pos->x;
    float dz = center->z - pos->z;
    float d2 = dx * dx + dz * dz;
    if (d2 <= rOuter * rOuter && d2 >= rInner * rInner && pos->y - center->y < height) {
        return 1;
    }
    return 0;
}

void ElectroshockWave_WaveDamage__FP4Mobyff10ESWaveType(Moby *self, float rOuter, float rInner, int type)
{
    Moby *objs[16];
    VEC3 center;
    VEC3 diff;
    union {
        FlameConfig fc;
        PoisonConfig pc;
    } cfg;
    int n;
    int i;

    n = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        objs, 16, &self->pos, rOuter, 0x469, 1, 0x36, 1);
    ScaleAdd3(&center, &self->pos, &self->up, -0.5f);

    for (i = 0; i < n; i++) {
        Moby *o = objs[i];
        if (o != 0 && o->cls != 0 && o->cls->f_20 != 0) {
            if (InRing(&center, &o->pos, rOuter, rInner, 1.0f)) {
                Sub3(&diff, &o->pos, &self->pos);
                Normalize3(&diff);
                if (type == 1) {
                    cfg.fc.f_00 = 75;
                    cfg.fc.f_04 = 2.0f;
                    cfg.fc.f_08 = 0xFFFFFFFF;
                    MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
                        o, &cfg.fc, D_L03_002DFA78[0].f_04, 0, 0, D_L03_002DFA78[0].f_0C, 1, G_mobyFlameDefaultEffect, 0);
                } else if (type == 2) {
                    const WaveEffect *poison = &D_L03_002DFA78[1];
                    cfg.pc.f_00 = 75;
                    cfg.pc.f_04 = poison->f_04;
                    cfg.pc.f_08 = poison->f_0C;
                    cfg.pc.f_10 = 0;
                    cfg.pc.f_0C = 0;
                    MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(o, &cfg.pc);
                }
            }
        }
    }
}
