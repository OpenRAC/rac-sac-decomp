/* SoundCrossfader_Init__FP15SoundCrossfader -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a crossfader with none of its three sounds playing.
 */

typedef struct SOUND_HANDLE {
    int id;                                 /* 0x00 */
} SOUND_HANDLE;

typedef struct SoundCrossfader {
    SOUND_HANDLE sounds[3];                 /* 0x00 */
    float unk_0C;                           /* 0x0C */
    unsigned char active;                   /* 0x10 */
} SoundCrossfader;

extern SOUND_HANDLE G_invalidSoundHandle;

void SoundCrossfader_Init__FP15SoundCrossfader(SoundCrossfader *self)
{
    int i;

    for (i = 0; i < 3; i++) {
        self->sounds[i] = G_invalidSoundHandle;
    }
    self->active = 0;
}
