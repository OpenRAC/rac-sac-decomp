/* Arena1Screwlevator_Refresh__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rolls the dice for each of the six chunks of the screw: a chunk is moved to the
 * new height, spawned or destroyed, with a chance that depends on the mode.
 */

typedef struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0x45 - 0x38];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    struct ScrewlevatorState *state; /* 0x58 */
} Moby;

typedef struct ScrewlevatorState {
    char pad_00[0x18];
    Moby *chunks[6];                /* 0x18 */
} ScrewlevatorState;

extern const float D_L03_002D4170[];
extern int rand(void);
extern void ScrewChunk_MoveToY__FP4Mobyf(Moby *self, float y);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *ScrewChunk_Spawn__FUiP4MobyP7MATRIX4(unsigned int index, Moby *owner, void *matrix);

void Arena1Screwlevator_Refresh__FP4Moby(Moby *self)
{
    ScrewlevatorState *state = self->state;
    int i;

    for (i = 0; i < 6; i++) {
        int present = rand() * (1.0f / 2147483648.0f) <= D_L03_002D4170[self->mode];

        if (state->chunks[i] != 0) {
            if (present) {
                ScrewChunk_MoveToY__FP4Mobyf(state->chunks[i], self->height);
            } else {
                MOBY_DestroyMoby__FP4MobybN21(state->chunks[i], 0, 1, 1);
                state->chunks[i] = 0;
            }
        } else if (present) {
            state->chunks[i] = ScrewChunk_Spawn__FUiP4MobyP7MATRIX4(i, self, self);
        }
    }
}
