/* CanActivate__29AmoeboidSmall_MoveToAttackPos -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: the enemy must be fully alerted and
 * the ControlledMoveToAttackPos conditions it is based on must hold.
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

typedef struct AmoeboidSmall_MoveToAttackPos {
    void *vtable;
    StateMachine *machine;      /* 0x04 */
} AmoeboidSmall_MoveToAttackPos;

extern int CanActivate__25ControlledMoveToAttackPos(AmoeboidSmall_MoveToAttackPos *self);

static __inline__ int CanActivateBase(AmoeboidSmall_MoveToAttackPos *self)
{
    return CanActivate__25ControlledMoveToAttackPos(self) != 0;
}

unsigned char CanActivate__29AmoeboidSmall_MoveToAttackPos(AmoeboidSmall_MoveToAttackPos *self)
{
    long long canActivate = 0;

    if (self->machine->moby->state->alertState == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
