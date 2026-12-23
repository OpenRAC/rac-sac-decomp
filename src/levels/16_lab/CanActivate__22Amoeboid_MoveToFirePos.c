/* CanActivate__22Amoeboid_MoveToFirePos -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: the enemy must be fully alerted and
 * the ControlledMoveToFirePos conditions it is based on must hold.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CanActivate__18Doppleganger_Melee.c.
 */

typedef struct EnemyState {
    char pad_00[0x50];
    int alertState;             /* 0x50 */
} EnemyState;

typedef struct Moby {
    char pad_00[0x58];
    EnemyState *state;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct Amoeboid_MoveToFirePos {
    void *vtable;
    StateMachine *machine;      /* 0x04 */
} Amoeboid_MoveToFirePos;

extern int CanActivate__23ControlledMoveToFirePos(Amoeboid_MoveToFirePos *self);

static __inline__ int CanActivateBase(Amoeboid_MoveToFirePos *self)
{
    return CanActivate__23ControlledMoveToFirePos(self) != 0;
}

unsigned char CanActivate__22Amoeboid_MoveToFirePos(Amoeboid_MoveToFirePos *self)
{
    long long canActivate = 0;

    if (self->machine->moby->state->alertState == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
