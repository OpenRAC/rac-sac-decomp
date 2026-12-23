/* SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the sound that belongs to the given level (0 to 1), fades it in and
 * fades the others out.
 */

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

extern float SOUND_GetVolume__FUi(unsigned int sound);
extern void SOUND_SetVolume__FUif(unsigned int sound, float volume);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float FadeIn(float volume, float rate)
{
    float value = volume + rate;
    float limit = 1.0f;

    return *Min(&value, &limit);
}

static __inline__ float FadeOut(float volume, float rate)
{
    float value = volume - rate;
    float limit = 0.0f;

    return *Max(&value, &limit);
}

void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(SoundCrossfader *self, const SoundCrossfaderConfig *config, float level)
{
    int i;

    self->current = level * config->count;
    if (self->current >= config->count) {
        self->current = config->count - 1;
    }
    for (i = 0; i < config->count; i++) {
        float volume = SOUND_GetVolume__FUi(self->sounds[i]);

        if (self->current == i) {
            volume = FadeIn(volume, config->rate);
        } else {
            volume = FadeOut(volume, config->rate);
        }
        SOUND_SetVolume__FUif(self->sounds[i], volume);
    }
}
