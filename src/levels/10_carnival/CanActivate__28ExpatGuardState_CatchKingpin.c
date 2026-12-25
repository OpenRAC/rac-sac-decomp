/* CanActivate__28ExpatGuardState_CatchKingpin -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The guard goes back to the Kingpin when it is not alerted and its mode says so.
 */

typedef struct GuardData {
    char pad_00[0x98];
    unsigned int alertLevel;        /* 0x98 */
} GuardData;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_CatchKingpin {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_CatchKingpin;

/* The result, one byte wide. */
typedef struct Bool {
    unsigned char value;
} Bool;

int CanActivate__28ExpatGuardState_CatchKingpin(ExpatGuardState_CatchKingpin *self)
{
    Moby *moby = self->machine->moby;

    Bool active;

    active.value = 0;
    if (moby->data->alertLevel == 0)
        active.value = moby->mode == 4;
    return active.value;
}
