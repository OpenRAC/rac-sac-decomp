/* CanActivate__21ExpatGuardState_Melee -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the base state's test, but only while the guard's mode is 3.
 */

typedef struct ExpatGuardData {
    char pad_00[0x98];
    int mode;              /* 0x98 */
} ExpatGuardData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatGuardData *data;  /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;            /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} ExpatGuardState;

extern int CanActivate__16ConditionalMelee(void *self);

static __inline__ int IsInMode(ExpatGuardData *data, int mode)
{
    return data->mode == mode;
}

int CanActivate__21ExpatGuardState_Melee(ExpatGuardState *self)
{
    ExpatGuardData *data = self->machine->moby->data;

    if (IsInMode(data, 3)) {
        return CanActivate__16ConditionalMelee(self);
    }
    return 0;
}
