/* ArenaMaceGladiatorConcrete_Explode__FP4Moby -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a block of concrete thrown by the mace gladiator: hurts the player
 * and the mobys next to it and scatters debris.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef void (*HitFn)(Moby *self, float damage, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct ConcreteState {
    Moby *owner;                    /* 0x00 */
} ConcreteState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    ConcreteState *state;           /* 0x58 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct DEBRIS_SphereEmitter {
    VEC3 pos;                       /* 0x00 */
    float floorHeight;              /* 0x0C */
    const void *params;             /* 0x10 */
} DEBRIS_SphereEmitter;

extern int G_levelId;
extern PLAYER *g_pActivePlayer;
extern int D_L03_00294D58;
extern char D_L03_00294D60[];
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source, int flag);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void EmitParticles__FiPC20DEBRIS_SphereEmitteriff(int system, const DEBRIS_SphereEmitter *emitter, int count, float scale, float spread);

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void ArenaMaceGladiatorConcrete_Explode__FP4Moby(Moby *self)
{
    ConcreteState *state = self->state;
    Moby *mobys[16];
    DEBRIS_SphereEmitter emitter;
    float damage;
    int type;
    int strength;
    int count;
    int i;

    damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x51798081, 0x1ABC6E71, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    type = ENEMYSTATS_GetAttackType__FUiUiUib(0x51798081, 0x1ABC6E71, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x51798081, 0x1ABC6E71, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    if (DistanceSq(&self->pos, &g_pActivePlayer->pos) < 0.9f * 0.9f) {
        PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(g_pActivePlayer, damage, type, strength, &self->pos, 0, state->owner, 0);
    }

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, &self->pos, 0.9f, 0x69, 1, 0x30, 1);
    for (i = 0; i < count; i++) {
        Moby *moby = mobys[i];

        if (moby->type->hit != 0) {
            moby->type->hit(moby, 0.0f, type, 0, &self->pos, 0, state->owner);
        }
    }

    emitter.params = D_L03_00294D60;
    CopyVec3(&emitter.pos, &self->pos);
    emitter.floorHeight = self->pos.y;
    EmitParticles__FiPC20DEBRIS_SphereEmitteriff(D_L03_00294D58, &emitter, 20, 1.0f, 0.1f);
}
