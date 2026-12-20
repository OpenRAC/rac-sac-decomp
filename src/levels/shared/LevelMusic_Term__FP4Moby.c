/* LevelMusic_Term__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the music stream and closes the music file held by the moby's
 * music state, when each is present.
 */

struct LevelMusicState {
    void *stream;     /* 0x00 SoundStreamInstance */
    int file;         /* 0x04 */
};

struct LevelMusicMoby {
    char pad0[0x58];
    struct LevelMusicState *music;   /* 0x58 */
};

extern void SNDSTREAM_StopInstance__FP19SoundStreamInstance(void *instance);
extern void HIT_fclose__FPi(int file);

void LevelMusic_Term__FP4Moby(struct LevelMusicMoby *moby)
{
    struct LevelMusicState *state = moby->music;

    if (state->stream != 0) {
        SNDSTREAM_StopInstance__FP19SoundStreamInstance(state->stream);
        state->stream = 0;
    }
    if (state->file != 0) {
        HIT_fclose__FPi(state->file);
    }
}
