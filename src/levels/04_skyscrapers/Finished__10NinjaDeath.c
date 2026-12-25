/* Finished__10NinjaDeath -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the death. When the flag at 0x30 of the data is clear, the flag at 0x18
 * is set, which makes the next start of this state set the one at 0x30; otherwise
 * the ninja goes on to his state at 0x1E8. Both ways end with their own return of
 * the same value, as in the original code.
 */

typedef struct NinjaState {
    char pad_00[0x1E8];
    char state_1E8[0x4];                    /* 0x1E8 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x58];
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct NinjaDeathData {
    char pad_00[0x30];
    unsigned char field_30;                 /* 0x30 */
} NinjaDeathData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    NinjaDeathData *data;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaDeath {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x8];
    void *nextState;                        /* 0x10 */
    char pad_14[0x4];
    unsigned char field_18;                 /* 0x18 */
} NinjaDeath;

int Finished__10NinjaDeath(NinjaDeath *self)
{
    NinjaDeathData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    NinjaState *state = moby->state;

    if (!data->field_30) {
        self->field_18 = 1;
        return 1;
    }
    self->nextState = &state->state_1E8;
    return 1;
}
