/* GetDesiredState__18CasinoGuard_Patrol -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks for the idle state when the patrol was interrupted, else for the
 * default state of the machine.
 */

typedef struct GuardData {
    char pad_00[0x94];
    unsigned char interrupted; /* 0x94 */
    char pad_95[0x63];
    char idleState[4];  /* 0xF8 */
} GuardData;

typedef struct Moby {
    char pad_00[0x58];
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_Patrol {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} CasinoGuard_Patrol;

extern void *GetDesiredStateDefault__12StateMachine(StateMachine *self);

void *GetDesiredState__18CasinoGuard_Patrol(CasinoGuard_Patrol *self)
{
    GuardData *data = self->machine->moby->data;

    if (data->interrupted)
        return data->idleState;
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
