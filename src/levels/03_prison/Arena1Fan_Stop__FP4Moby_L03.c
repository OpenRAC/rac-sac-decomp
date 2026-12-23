/* Arena1Fan_Stop__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the running fan: ends its loop sound and plays the spin-down sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;   /* 0x00 */
    unsigned int word_04;   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct FanState {
    char pad_00[0x318];
    unsigned int loopSound; /* 0x318 */
} FanState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x58 - 0x46];
    FanState *state;        /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE D_L03_003D5B08;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void Arena1Fan_Stop__FP4Moby(Moby *self)
{
    if (self->mode != 0) {
        FanState *state = self->state;

        if (SOUND_IsHandleValid__FUi(state->loopSound)) {
            SOUND_StopPositionalSound__FUib(state->loopSound, 1);
        }
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L03_003D5B08, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        self->mode = 3;
    }
}
