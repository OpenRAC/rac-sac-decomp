/* LevelMusic_StopCurrent__FUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the music stream of one channel, empties the channel and keeps the music
 * from being started again.
 */

struct SoundStreamInstance;

typedef struct LevelMusicState {
    struct SoundStreamInstance *stream; /* 0x00 */
    char pad_04[9];
    unsigned char loop;             /* 0x0D */
} LevelMusicState;

typedef struct Moby {
    char pad_00[0x58];
    LevelMusicState *state;         /* 0x58 */
} Moby;

extern Moby *D_L01_0026C190[];
extern void SNDSTREAM_StopInstance__FP19SoundStreamInstance(struct SoundStreamInstance *instance);

void LevelMusic_StopCurrent__FUi(unsigned int channel)
{
    Moby **current = &D_L01_0026C190[channel];

    if (*current != 0) {
        LevelMusicState *state = (*current)->state;

        if (state->stream != 0) {
            SNDSTREAM_StopInstance__FP19SoundStreamInstance(state->stream);
            state->stream = 0;
        }
        *current = 0;
        state->loop = 0;
    }
}
