/* LevelMusic_Fade__FUib -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fades the music stream of one slot down or back up to full volume.
 */

typedef struct LevelMusicState {
    void *stream;          /* 0x00 */
    char pad_04[0xB];
    unsigned char faded;   /* 0x0F */
} LevelMusicState;

typedef struct Moby {
    char pad_00[0x58];
    LevelMusicState *state;   /* 0x58 */
} Moby;

extern Moby *D_L01_0026C190[];
extern void SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(void *inst, float from, float to);

void LevelMusic_Fade__FUib(unsigned int slot, int in)
{
    Moby *moby = D_L01_0026C190[slot];

    if (moby != 0) {
        LevelMusicState *state = moby->state;

        if (in) {
            SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(state->stream, 1.75f, 1.0f);
            state->faded = 0;
        } else {
            SNDSTREAM_FadeInstance__FP19SoundStreamInstanceff(state->stream, 0.25f, 0.01f);
            state->faded = 1;
        }
    }
}
