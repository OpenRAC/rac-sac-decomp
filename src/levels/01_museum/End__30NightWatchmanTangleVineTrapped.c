/* End__30NightWatchmanTangleVineTrapped -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the watchman from the tangle vine and gives him his normal colour back.
 */

typedef struct NightWatchmanState {
    char pad_00[0x89];
    unsigned char field_89;                 /* 0x89 */
} NightWatchmanState;

typedef struct Moby {
    char pad_00[0x58];
    NightWatchmanState *state;              /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;                     /* 0x6C */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    void *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct TangleVineTrap {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} TangleVineTrap;

extern void End__14TangleVineTrap(TangleVineTrap *self);

void End__30NightWatchmanTangleVineTrapped(TangleVineTrap *self)
{
    Moby *moby;
    NightWatchmanState *state;

    End__14TangleVineTrap(self);
    moby = self->machine->moby;
    state = moby->state;
    state->field_89 = 1;
    moby->color = 0xFFAAAAAA;
}
