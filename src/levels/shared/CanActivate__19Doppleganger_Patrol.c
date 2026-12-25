/* CanActivate__19Doppleganger_Patrol -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the doppleganger can patrol: patrolling is allowed and has a path, the
 * awake flag is the one the configuration asks for, and the suspicion is zero.
 */

typedef struct DopplegangerParams {
    char pad_00[0x3F];
    unsigned char patrolDisabled;           /* 0x3F */
    void *path;                             /* 0x40 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char awake;                    /* 0x3D */
    char pad_3E[0x16];
    unsigned int suspicion;                 /* 0x54 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x54];
    DopplegangerParams *params;             /* 0x54 */
    DopplegangerState *state;               /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct PatrolConfig {
    char pad_00[0xC];
    unsigned char awake;                    /* 0x0C */
} PatrolConfig;

typedef struct Doppleganger_Patrol {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const PatrolConfig *config;             /* 0x0C */
} Doppleganger_Patrol;

/* Tells whether the doppleganger's suspicion is zero. */
static __inline__ int IsCalm(const DopplegangerState *state)
{
    return state->suspicion == 0;
}

unsigned char CanActivate__19Doppleganger_Patrol(Doppleganger_Patrol *self)
{
    Moby *moby = self->machine->moby;
    const DopplegangerParams *params = moby->params;
    const DopplegangerState *state = moby->state;
    long long canActivate = 0;

    if (!params->patrolDisabled && params->path != 0 && state->awake == self->config->awake)
        canActivate = IsCalm(state);
    return canActivate;
}
