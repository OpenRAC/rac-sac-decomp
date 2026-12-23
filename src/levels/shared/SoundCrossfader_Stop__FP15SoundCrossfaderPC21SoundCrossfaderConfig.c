/* SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops every sound of the crossfader and marks it as not playing.
 */

typedef struct SoundCrossfader {
    unsigned int handles[4];        /* 0x00 */
    unsigned char playing;          /* 0x10 */
} SoundCrossfader;

typedef struct SoundCrossfaderConfig {
    float fadeRange;                /* 0x00 */
    int soundCount;                 /* 0x04 */
    float invFadeRange;             /* 0x08 */
} SoundCrossfaderConfig;

extern void MOBY_StopSound__FUi(unsigned int handle);

void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(SoundCrossfader *self, const SoundCrossfaderConfig *config)
{
    int i;

    for (i = 0; i < config->soundCount; i++) {
        MOBY_StopSound__FUi(self->handles[i]);
    }
    self->playing = 0;
}
