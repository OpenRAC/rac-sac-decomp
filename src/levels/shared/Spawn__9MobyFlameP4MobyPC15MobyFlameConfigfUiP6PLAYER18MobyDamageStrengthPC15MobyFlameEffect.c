/* Spawn__9MobyFlameP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthPC15MobyFlameEffect -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a moby on fire: copies the configuration, attaches the flame, keeps who
 * lit it and starts its sound. The damage is kept only for a moby whose type has a
 * non-zero word at 0x20.
 * The result of the attach method is not used.
 */

typedef struct PLAYER PLAYER;

typedef struct MobyType {
    char pad_00[0x20];
    int unk_20;                             /* 0x20 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
} Moby;

struct MobyFlame;

/* One virtual method: the adjustment of the object, then the code. */
typedef struct MobyFlameMethod {
    short delta;
    short index;
    int (*call)(void *self, void *moby);
} MobyFlameMethod;

typedef struct MobyFlameVTable {
    char pad_00[0x10];
    MobyFlameMethod remove;              /* 0x10 */
    MobyFlameMethod attach;              /* 0x18 */
    MobyFlameMethod detach;              /* 0x20 */
} MobyFlameVTable;

typedef struct MobyFlameConfig {
    unsigned int duration;                  /* 0x00 */
    float unk_04;                           /* 0x04 */
    unsigned int spreadInterval;            /* 0x08 */
    float spreadRange;                      /* 0x0C */
} MobyFlameConfig;

typedef struct GENPAR_MobyFlameFireConfig GENPAR_MobyFlameFireConfig;

/* One of the two fires of an effect; -1 for no particle system. */
typedef struct MobyFlameFire {
    int system;                             /* 0x00 */
    const GENPAR_MobyFlameFireConfig *config; /* 0x04 */
    float maxRate;                          /* 0x08 */
    float minRate;                          /* 0x0C */
} MobyFlameFire;

typedef struct MobyFlameEffect {
    MobyFlameFire fires[2];                 /* 0x00 */
    int firecracker;                        /* 0x20 */
} MobyFlameEffect;

typedef struct MobyFlame {
    char pad_00[0x8];
    const MobyFlameVTable *vtable;          /* 0x08 */
    float fireCount[2];                     /* 0x0C */
    float dripCount;                        /* 0x14 */
    float inverseDuration;                  /* 0x18 */
    unsigned int sound;                     /* 0x1C */
    int unk_20;                             /* 0x20 */
    unsigned int timeLeft;                  /* 0x24 */
    unsigned int spreadCount;               /* 0x28 */
    Moby *moby;                             /* 0x2C */
    MobyFlameConfig config;                 /* 0x30 */
    unsigned int maxSpread;                 /* 0x40 */
    const MobyFlameEffect *effect;          /* 0x44 */
    float damage;                           /* 0x48 */
    int strength;                           /* 0x4C */
    unsigned int gadget;                    /* 0x50 */
    PLAYER *player;                         /* 0x54 */
    struct MobyFlame *next;                 /* 0x58 */
} MobyFlame;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE g_globalSoundHandle;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int b, float distance, unsigned char c, int d);

void Spawn__9MobyFlameP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthPC15MobyFlameEffect(MobyFlame *self, Moby *moby, const MobyFlameConfig *config, float damage, unsigned int gadget, PLAYER *player, int strength, const MobyFlameEffect *effect)
{
    int i;

    self->moby = moby;
    self->config.spreadRange = config->spreadRange;
    self->config.spreadInterval = config->spreadInterval;
    self->config.duration = config->duration;
    self->config.unk_04 = config->unk_04;
    self->timeLeft = config->duration;
    self->vtable->attach.call((char *)self + self->vtable->attach.delta, moby);
    if (moby != 0 && moby->type != 0 && moby->type->unk_20 != 0) {
        self->damage = damage;
    } else {
        self->damage = 0.0f;
    }
    self->gadget = gadget;
    self->player = player;
    self->strength = strength;
    self->inverseDuration = 1.0f / config->duration;
    self->effect = effect;
    self->spreadCount = 0;
    self->unk_20 = 0;
    self->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &g_globalSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    for (i = 0; i < 2; i++) {
        self->fireCount[i] = 0.0f;
    }
    self->dripCount = 0.0f;
}
