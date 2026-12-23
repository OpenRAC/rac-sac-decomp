/* Arena1Screwlevator_Move__FP4Mobyff -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the screwlevator up or down, wrapping its height, and turns its skirt; the
 * chunks follow, or are drawn anew when the height wrapped around.
 */

typedef struct ScrewlevatorState {
    char pad_00[0x18];
    struct Moby *chunks[6];         /* 0x18 */
    int sound;                      /* 0x30 */
} ScrewlevatorState;

typedef struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0x58 - 0x38];
    ScrewlevatorState *state;       /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float idleTime;                 /* 0x70 */
} Moby;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPitchScale__FUif(unsigned int handle, float scale);
extern void ScrewChunk_MoveToY__FP4Mobyf(Moby *self, float y);
extern void Arena1Screwlevator_Moved__FP4Moby(Moby *self);
extern void Arena1Screwlevator_TurnSkirt__FP4Mobyf(Moby *self, float turns);
extern void Arena1Screwlevator_Refresh__FP4Moby(Moby *self);

static __inline__ void SetWrappedHeight(Moby *self, float distance, float low, float high, float *unwrapped)
{
    float height = self->height + distance;

    self->height = height;
    *unwrapped = height;
    if (height < low) {
        height = high - (low - height);
        self->height = height;
    } else if (height > high) {
        height = height - high + low;
        self->height = height;
    }
}

void Arena1Screwlevator_Move__FP4Mobyff(Moby *self, float distance, float pitch)
{
    ScrewlevatorState *state = self->state;
    float height;
    int i;

    self->idleTime = 0.0f;
    SetWrappedHeight(self, distance, -15.2f, 15.2f, &height);
    Arena1Screwlevator_Moved__FP4Moby(self);
    Arena1Screwlevator_TurnSkirt__FP4Mobyf(self, distance * 0.06578f);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_SetPitchScale__FUif(state->sound, pitch);
    }
    if (self->height == height) {
        for (i = 0; i < 6; i++) {
            if (state->chunks[i] != 0) {
                ScrewChunk_MoveToY__FP4Mobyf(state->chunks[i], self->height);
            }
        }
    } else {
        Arena1Screwlevator_Refresh__FP4Moby(self);
    }
}
