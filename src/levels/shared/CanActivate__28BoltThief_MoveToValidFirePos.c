/* CanActivate__28BoltThief_MoveToValidFirePos -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: the enemy must be fully alerted and
 * the MoveToValidFirePosLOS conditions it is based on must hold.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CanActivate__18Doppleganger_Melee.c.
 */

typedef struct EnemyState {
    char pad_00[0x54];
    int alertState;             /* 0x54 */
} EnemyState;

typedef struct Moby {
    char pad_00[0x58];
    EnemyState *state;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_MoveToValidFirePos {
    void *vtable;
    StateMachine *machine;      /* 0x04 */
} BoltThief_MoveToValidFirePos;

extern int CanActivate__21MoveToValidFirePosLOS(BoltThief_MoveToValidFirePos *self);

static __inline__ int CanActivateBase(BoltThief_MoveToValidFirePos *self)
{
    return CanActivate__21MoveToValidFirePosLOS(self) != 0;
}

unsigned char CanActivate__28BoltThief_MoveToValidFirePos(BoltThief_MoveToValidFirePos *self)
{
    long long canActivate = 0;

    if (self->machine->moby->state->alertState == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
