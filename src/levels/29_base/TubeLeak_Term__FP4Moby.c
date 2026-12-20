/* TubeLeak_Term__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates a tube leak: stops each of the sound handles held by its
 * sound record that is still valid.
 */

typedef struct TubeLeakSound {
    char pad_00[0x14];
    unsigned int h14;           /* 0x14 */
    unsigned int h18;           /* 0x18 */
    unsigned int h1C;           /* 0x1C */
} TubeLeakSound;

typedef struct Moby {
    char pad_00[0x58];
    TubeLeakSound *snd;         /* 0x58 */
} Moby;

extern int G_invalidSoundHandle;
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

void TubeLeak_Term__FP4Moby(Moby *self)
{
    TubeLeakSound *snd = self->snd;

    if (SOUND_IsHandleValid__FUi(snd->h14)) {
        SOUND_StopPositionalSound__FUib(snd->h14, 1);
    }
    if (snd->h18 != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(snd->h18, 1);
    }
    if (snd->h1C != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(snd->h1C, 1);
    }
}
