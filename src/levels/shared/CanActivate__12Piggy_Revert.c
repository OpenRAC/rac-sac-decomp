/* CanActivate__12Piggy_Revert -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the piggy may revert: it is in its dying mode and still marked as transformed.
 */

typedef struct PiggyState {
    char pad_00[0x70];
    unsigned char transformed;      /* 0x70 */
} PiggyState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PiggyState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Piggy_Revert {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Piggy_Revert;

/* A truth value of one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

int CanActivate__12Piggy_Revert(Piggy_Revert *self)
{
    Moby *moby = self->machine->moby;
    Bool8 revert;

    revert.value = 0;
    if (moby->mode == 2) {
        revert.value = moby->state->transformed != 0;
    }
    return revert.value;
}
