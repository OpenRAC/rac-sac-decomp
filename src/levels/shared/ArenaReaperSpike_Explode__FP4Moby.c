/* ArenaReaperSpike_Explode__FP4Moby -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows a reaper spike up: hurts the player when he is close, hits every
 * object around it on behalf of the reaper that threw it, and plays the sound.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct Moby Moby;

typedef void (*HitFn)(Moby *self, float amount, int type, int strength, const VEC3 *pos,
                      const VEC3 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                  /* 0x20 */
} MobyType;

typedef struct SpikeState {
    Moby *owner;                /* 0x00 */
} SpikeState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x4];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    SpikeState *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;         /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

extern int G_levelId;
extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L03_003D7728;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
    PLAYER *player, float amount, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source, int flag);
extern void ArenaReaperBeast_ModAccuracy__FP4Mobyb(Moby *self, int hit);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *self, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float range, unsigned char priority, int flag);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void ArenaReaperSpike_Explode__FP4Moby(Moby *self)
{
    Moby *hits[16];
    Moby *owner = self->state->owner;
    float damage;
    int type;
    int strength;
    int count;
    int i;

    if ((owner->flags & 0xF) != 1)
        owner = 0;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x28, &self->pos);

    damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0xF2CFE68F, 0x6437B3DF, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    type = ENEMYSTATS_GetAttackType__FUiUiUib(0xF2CFE68F, 0x6437B3DF, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0xF2CFE68F, 0x6437B3DF, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    if (DistanceSquared(&self->pos, &g_pActivePlayer->pos) < 0.9f * 0.9f) {
        PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
            g_pActivePlayer, damage, type, strength, &self->pos, 0, owner, 0);
        if (owner)
            ArenaReaperBeast_ModAccuracy__FP4Mobyb(owner, 1);
    } else {
        if (owner)
            ArenaReaperBeast_ModAccuracy__FP4Mobyb(owner, 0);
    }

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        hits, 16, &self->pos, 0.9f, 0x69, 1, 0x30, 1);
    for (i = 0; i < count; i++) {
        if (hits[i]->type->hit)
            hits[i]->type->hit(hits[i], 0.0f, type, 0, &self->pos, 0, owner);
    }

    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D7728, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
