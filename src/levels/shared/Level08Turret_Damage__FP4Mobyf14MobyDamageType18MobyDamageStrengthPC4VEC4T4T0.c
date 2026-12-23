/* Level08Turret_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes damage from the turret's health. A destroyed turret either starts to
 * burn and leaves the world grid, or is removed at once.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct TurretParams {
    char pad_00[0xD];
    unsigned char burns;            /* 0x0D */
} TurretParams;

typedef struct TurretState {
    float health;                   /* 0x00 */
    int unk_04;                     /* 0x04 */
    WorldGridTransientLink link;    /* 0x08 */
    char pad_20[0x58];
    unsigned int sound;             /* 0x78 */
} TurretState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    TurretParams *params;           /* 0x54 */
    TurretState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct SoundHandle SoundHandle;

extern unsigned int G_invalidSoundHandle;
extern const SoundHandle D_L22_003C2030;

extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

int Level08Turret_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
    Moby *attacker)
{
    TurretState *state = self->state;
    TurretParams *params = self->params;

    if (attacker->type->id == 0xC3D23E56) {
        damage = 9999.0f;
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
    state->health -= damage;
    if (state->health <= 0.0f) {
        self->flags |= 8;
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            MOBY_StopSound__FUi(state->sound);
            state->sound = G_invalidSoundHandle;
        }
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C2030, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        if (params->burns) {
            self->flags |= 0x20;
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &self->pos);
            Unlink(&state->link);
            self->phase = 6;
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xAA2CD93E, 0x9643BA05, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        } else {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        return 3;
    }
    return 2;
}
