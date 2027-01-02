/* ArenaReaperBeastAcidCloud_Update__FP4Mobyf -- 1092 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the acid cloud of the reaper beast: ends it when its time is over, emits its dust while
 * it is young, keeps a trail of up to five points behind it, and poisons the player and the other
 * creatures near each point of the trail.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0x14];
} DUST_SphereEmitter;

typedef struct MobyPoisonConfig {
    int unk_00;                     /* 0x00 */
    float damage;                   /* 0x04 */
} MobyPoisonConfig;

typedef struct AcidCloud {
    VEC3 trail[5];                  /* 0x00 */
    unsigned int last;              /* 0x3C */
    float dustStart;                /* 0x40 */
    float smokeStart;               /* 0x44 */
} AcidCloud;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int name;              /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    AcidCloud *cloud;               /* 0x58 */
    char pad_5C[0x14];
    float lifeTime;                 /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern int D_L03_00295070;
extern int D_L03_00295074;
extern DUST_SphereEmitter D_L03_00295078;
extern DUST_SphereEmitter D_L03_00295098;
extern MobyPoisonConfig D_L03_002950B8;
extern float floorf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(Moby *moby, const MobyPoisonConfig *config);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **found, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Emits the whole particles due at `rate` per update when there are more than
 * `minimum`, and keeps the fraction left in `start`. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *start, float rate, float minimum)
{
    float step = 1.0f / rate;
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int) count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

void ArenaReaperBeastAcidCloud_Update__FP4Mobyf(Moby *moby, float step)
{
    AcidCloud *cloud = moby->cloud;
    VEC3 moved;
    Moby *found[32];
    unsigned int i;

    moby->lifeTime -= step;
    if (moby->lifeTime < 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    if (moby->lifeTime > 6.6f)
        return;
    if (moby->lifeTime > 5.2f) {
        Copy(&D_L03_00295078.pos, &moby->pos);
        Copy(&D_L03_00295098.pos, &moby->pos);
        EmitDust(D_L03_00295070, &D_L03_00295078, &cloud->dustStart, 30.0f / 14.0f, 0.0f);
        EmitDust(D_L03_00295074, &D_L03_00295098, &cloud->smokeStart, 30.0f / 14.0f, 0.0f);
    }
    Sub(&moved, &cloud->trail[cloud->last], &cloud->trail[cloud->last - 1]);
    if (cloud->last < 4 && LengthSquared(&moved) > 9.9224987f)
        cloud->last++;
    Copy(&cloud->trail[cloud->last], &moby->pos);
    for (i = 0; i <= cloud->last; i++) {
        unsigned int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            found, 32, &cloud->trail[i], 1.8f, 0x29, 1, 0xA, 1);
        unsigned int j;

        for (j = 0; j < count; j++) {
            if (found[j] == g_pActivePlayer->moby) {
                D_L03_002950B8.damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x93DC5219, 0xFB2291CA, G_levelId,
                                                                      GLOBALVARS_IsInReplayMode__Fv()) * (1.0f / 25.0f) * 0.2f;
                MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(found[j], &D_L03_002950B8);
            } else if (found[j]->type->name != 0xF2CFE68F) {
                D_L03_002950B8.damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x93DC5219, 0xFB2291CA, G_levelId,
                                                                      GLOBALVARS_IsInReplayMode__Fv()) / 25.0f;
                MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(found[j], &D_L03_002950B8);
            }
        }
    }
}
