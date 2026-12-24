/* Spawn__14LightningStormP4MobyPC20LightningStormConfig -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the storm to a moby with the given configuration, resets its
 * emission and strike state, and starts the storm's looping sound.
 */

typedef struct Moby Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct LightningStormConfig {
    int duration; /* 0x00 */
    float scale;  /* 0x04 */
} LightningStormConfig;

typedef struct LightningStorm LightningStorm;

typedef struct VirtualSlot {
    short delta;
    short index;
    void (*call)(void *self);
} VirtualSlot;

typedef struct LightningStormVtable {
    VirtualSlot slot_00[3]; /* 0x00 */
    VirtualSlot slot_18;    /* 0x18 */
} LightningStormVtable;

struct LightningStorm {
    int unk_00;
    int unk_04;
    const LightningStormVtable *vtable; /* 0x08 */
    const LightningStormConfig *config; /* 0x0C */
    float matrix[4][4];                 /* 0x10 */
    float cloudCount;                   /* 0x50 */
    float flashCount;                   /* 0x54 */
    unsigned char striking;             /* 0x58 */
    unsigned char triggered;            /* 0x59 */
    Moby *target;                       /* 0x5C */
    float height;                       /* 0x60 */
    float flashRate;                    /* 0x64 */
    unsigned char active;               /* 0x68 */
    unsigned int timer;                 /* 0x6C */
    Moby *owner;                        /* 0x70 */
    int sound;                          /* 0x74 */
};

extern SOUND_ASSET_HANDLE g_lightningStorm_SoundHandles[];
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int loop, float range, unsigned char channel, int follow);

void Spawn__14LightningStormP4MobyPC20LightningStormConfig(LightningStorm *self, Moby *moby, const LightningStormConfig *config)
{
    self->owner = moby;
    self->config = config;
    self->active = 1;
    self->timer = config->duration;
    self->vtable->slot_18.call((char *)self + self->vtable->slot_18.delta);
    self->cloudCount = 0.0f;
    self->flashCount = 0.0f;
    self->target = 0;
    self->triggered = 0;
    self->striking = 0;
    self->height = 0.0f;
    self->flashRate = 0.0f;
    self->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &g_lightningStorm_SoundHandles[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
