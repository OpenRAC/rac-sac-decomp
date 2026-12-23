/* Spawn__8TeleportP4MobyPC14TeleportConfig -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the teleport effect on a moby: takes the duration and the value range from
 * the configuration, works out the change per frame and plays the teleport sound.
 */

typedef struct Moby Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct TeleportConfig {
    unsigned int duration;          /* 0x00 */
    float start;                    /* 0x04 */
    float end;                      /* 0x08 */
} TeleportConfig;

typedef struct Teleport Teleport;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)(void *self);       /* 0x04 */
} VirtualEntry;

typedef struct TeleportVTable {
    VirtualEntry entries[4];        /* 0x00 */
} TeleportVTable;

struct Teleport {
    char pad_00[8];
    const TeleportVTable *vtable;   /* 0x08 */
    const TeleportConfig *config;   /* 0x0C */
    float value;                    /* 0x10 */
    int frame;                      /* 0x14 */
    float rate;                     /* 0x18 */
    unsigned int framesLeft;        /* 0x1C */
    Moby *moby;                     /* 0x20 */
};

extern const SOUND_ASSET_HANDLE g_globalSoundHandle[];
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag,
    float distance, unsigned char channel, int loop);

static __inline__ const SOUND_ASSET_HANDLE *SoundAt(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

/* Common start of every moby effect: remember its source and restart it. */
static __inline__ void SpawnEffect(Teleport *self, Moby *moby, const TeleportConfig *config)
{
    const VirtualEntry *entry;

    self->config = config;
    self->moby = moby;
    self->framesLeft = config->duration;
    entry = &self->vtable->entries[3];
    entry->func((char *)self + entry->delta);
}

void Spawn__8TeleportP4MobyPC14TeleportConfig(Teleport *self, Moby *moby,
                                              const TeleportConfig *config)
{
    SpawnEffect(self, moby, config);
    self->config = config;
    self->moby = moby;
    self->rate = (config->end - config->start) / config->duration;
    self->value = config->start;
    self->frame = 0;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, SoundAt(g_globalSoundHandle, 3),
                                                          1.0f, 1.0f, 1, 1.0f, 0, 0);
}
