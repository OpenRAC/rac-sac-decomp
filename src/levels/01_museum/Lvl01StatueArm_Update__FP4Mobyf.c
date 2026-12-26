/* Lvl01StatueArm_Update__FP4Mobyf -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a statue arm: once it is switched on it plays its sound and steps through
 * its poses, each for the time given in a table; after the last pose it is
 * finished and the sound stops.
 *
 * Whether the arm stands still is worked out at the start of a step and never read: the compiler
 * removes the test and leaves the copy of the pose number that it made before it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct StatueArmPose {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} StatueArmPose;

typedef struct StatueArmState {
    unsigned char on;               /* 0x00 */
    char pad_01[0x5B];
    float progress;                 /* 0x5C */
    int pose;                       /* 0x60 */
    unsigned int sound;             /* 0x64 */
} StatueArmState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    StatueArmState *state;          /* 0x58 */
    char pad_5C[0x14];
    float life;                     /* 0x70 */
} Moby;

extern SOUND_ASSET_HANDLE D_L01_003B07B0;
extern const StatueArmPose D_L01_002AC868[];
extern unsigned int G_invalidSoundHandle;

extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int loop, float a, float b, float c);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int fade);
extern void Lvl01StatueArm_Moved__FP4Moby(Moby *moby);

void Lvl01StatueArm_Update__FP4Mobyf(Moby *self, float dt)
{
    StatueArmState *state = self->state;
    int pose;
    int stopped;

    switch (self->mode) {
    case 0:
        if (state->on) {
            state->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L01_003B07B0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            self->mode = 1;
            state->progress = 1.0f;
            state->pose = 0;
        }
        break;
    case 1:
        pose = state->pose;
        stopped = !state->on || state->pose < 0;
        state->progress -= D_L01_002AC868[state->pose].speed;
        if (state->progress <= 0.0f) {
            if (pose == 0) {
                self->mode = 2;
                if (SOUND_IsHandleValid__FUi(state->sound)) {
                    SOUND_StopPositionalSound__FUib(state->sound, 1);
                    state->sound = G_invalidSoundHandle;
                }
                self->life = 0.0f;
            } else {
                state->pose--;
                state->progress = 1.0f;
            }
        }
        Lvl01StatueArm_Moved__FP4Moby(self);
        break;
    }
}
