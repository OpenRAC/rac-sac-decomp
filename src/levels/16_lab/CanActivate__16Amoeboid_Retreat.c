/* CanActivate__16Amoeboid_Retreat -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this behaviour can start: the enemy must be fully alerted and
 * the BackAway conditions it is based on must hold.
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

typedef struct Amoeboid_Retreat {
    void *vtable;
    StateMachine *machine;      /* 0x04 */
} Amoeboid_Retreat;

extern int CanActivate__8BackAway(Amoeboid_Retreat *self);

static __inline__ int CanActivateBase(Amoeboid_Retreat *self)
{
    return CanActivate__8BackAway(self) != 0;
}

unsigned char CanActivate__16Amoeboid_Retreat(Amoeboid_Retreat *self)
{
    long long canActivate = 0;

    if (self->machine->moby->state->alertState == 3)
        canActivate = CanActivateBase(self);
    return canActivate;
}
