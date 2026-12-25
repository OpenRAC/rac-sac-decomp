/* Lvl03Piano_Activate__FP4Mobyb -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the piano, with a sound, when it is idle, or sends it from its first
 * mode to the second one; the flag of the caller is kept in the state.
 */

typedef struct PianoState {
    char pad_00[4];
    unsigned char flag; /* 0x04 */
} PianoState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;  /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    PianoState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70, counts up in mode 1, angle left to turn in mode 2 */
} Moby;

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);

void Lvl03Piano_Activate__FP4Mobyb(Moby *self, int flag)
{
    PianoState *state = self->state;

    if (self->mode == 0) {
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xA0D57B90, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        self->timer = 0.0f;
        self->mode = 1;
        self->phase = 0;
    } else if (self->mode == 1) {
        self->timer = 0.314159274f;
        self->mode = 2;
        self->phase = 0;
    }
    state->flag = flag;
}
