/* SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts all sounds of a crossfader on a moby, only the one that belongs to the
 * given level (0 to 1) audible.
 */

struct Moby;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    unsigned int sounds[3];     /* 0x00 */
    int current;                /* 0x0C */
    unsigned char active;       /* 0x10 */
} SoundCrossfader;

typedef struct {
    int unk_00;
    int count;                  /* 0x04 */
    float rate;                 /* 0x08 */
} SoundCrossfaderConfig;

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(struct Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume,
    float pitch, int loop, float distance, unsigned char a6, int a7);

void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *self,
    struct Moby *moby, const SOUND_ASSET_HANDLE *handles, const SoundCrossfaderConfig *config, float level)
{
    int i;

    self->current = level * config->count;
    if (self->current >= config->count) {
        self->current = config->count - 1;
    }
    for (i = 0; i < config->count; i++) {
        self->sounds[i] = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &handles[i], i == self->current ? 1.0f : 0.0f,
            1.0f, 1, 1.0f, 0, 0);
    }
    self->active = 1;
}
