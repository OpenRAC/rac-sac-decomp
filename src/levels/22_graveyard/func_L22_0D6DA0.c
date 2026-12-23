/* func_L22_0D6DA0 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the object's mode. Mode 1 switches the linked object off and stops the
 * looping sound; mode 2 toggles the phase, switches the linked object on and
 * starts the sound.
 */

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct LinkedParams {
    char pad_00[6];
    unsigned char active;       /* 0x06 */
} LinkedParams;

typedef struct State State;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    LinkedParams *params;       /* 0x54 */
    State *state;               /* 0x58 */
} Moby;

struct State {
    char pad_00[8];
    Moby *linked;               /* 0x08 */
    unsigned char unk_0C;
    unsigned char unk_0D;
    char pad_0E[2];
    unsigned int sound;         /* 0x10 */
    SoundHandle soundAsset;     /* 0x14 */
};

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

void func_L22_0D6DA0(Moby *self, int mode)
{
    State *state = self->state;

    switch (mode) {
    case 1:
        if (state->linked)
            state->linked->params->active = 0;
        state->unk_0C = 0;
        state->unk_0D = 0;
        if (SOUND_IsHandleValid__FUi(state->sound))
            MOBY_StopSound__FUi(state->sound);
        break;
    case 2:
        self->phase = !self->phase;
        if (state->linked)
            state->linked->params->active = 1;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &state->soundAsset, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    }
    self->mode = mode;
}
