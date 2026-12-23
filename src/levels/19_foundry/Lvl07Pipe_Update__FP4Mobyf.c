/* Lvl07Pipe_Update__FP4Mobyf -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a pipe leak steam and hurt Clank: keeps its sound playing while it is open,
 * and puts the pipe to rest once it has been closed.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct PipeState {
    char pad_00[8];
    unsigned char leaking;          /* 0x08 */
    int sound;                      /* 0x0C */
} PipeState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PipeState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L19_003BF168;   /* steam sound */

extern void Lvl07Pipe_UpdateSteam__FP4Moby(Moby *self);
extern void Lvl07Pipe_CheckForClank__FP4Moby(Moby *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int loop,
    float distance, unsigned char channel, int flag);

/* Stops the leak for good. */
static __inline__ void StopLeak(Moby *self)
{
    self->state->leaking = 0;
    self->mode = 2;
}

void Lvl07Pipe_Update__FP4Mobyf(Moby *self, float dt)
{
    PipeState *state = self->state;

    Lvl07Pipe_UpdateSteam__FP4Moby(self);
    Lvl07Pipe_CheckForClank__FP4Moby(self);
    switch (self->mode) {
    case 0:
        if (state->sound == G_invalidSoundHandle)
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L19_003BF168, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    case 1:
        StopLeak(self);
        break;
    case 2:
        self->flags |= 0x10;
        break;
    }
}
