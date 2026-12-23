/* DestructibleCover_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes one stage off the cover for each hit outside the delay after the last
 * one, and destroys the cover after the last stage.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    float matrix[3][4];             /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

/* Settings of one kind of cover. */
typedef struct DestructibleCoverConfig {
    unsigned int form;              /* 0x00 */
    unsigned int numStages;         /* 0x04 */
    float damageDelay;              /* 0x08 */
    void *shrapnel;                 /* 0x0C */
    char pad_10[4];
    unsigned int attributes;        /* 0x14 */
    char pad_18[0x34];
} DestructibleCoverConfig;

typedef struct SoundHandle {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
} SoundHandle;

typedef struct DestructibleCoverState {
    char pad_00[0x18];
    unsigned int stage;             /* 0x18 */
    char pad_1C[4];
    const DestructibleCoverConfig *config;  /* 0x20 */
    SoundHandle hitSound;           /* 0x24 */
    SoundHandle breakSound;         /* 0x2C */
} DestructibleCoverState;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void DestructibleCover_SpawnBreakables__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos);
extern void DestructibleCover_UpdateMeshGroups__FP4Moby(Moby *self);
extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float scale);

int DestructibleCover_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    DestructibleCoverState *state = self->state;

    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &state->hitSound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    if (self->timer != 0.0f)
        return 0;

    DestructibleCover_SpawnBreakables__FP4MobyPC4VEC3(self, (const VEC3 *)pos);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &state->breakSound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    state->stage++;
    if (state->stage == state->config->numStages) {
        BREAKABLE_EmitSmokeCenter__FPC4VEC3f(&self->pos, 0.5f);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 3;
    }
    DestructibleCover_UpdateMeshGroups__FP4Moby(self);
    self->timer = state->config->damageDelay;
    return 2;
}
