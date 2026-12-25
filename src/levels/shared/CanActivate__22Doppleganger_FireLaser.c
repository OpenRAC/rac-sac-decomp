/* CanActivate__22Doppleganger_FireLaser -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the doppleganger can fire: it is revealed and in phase 3, its
 * attack delay has run out, the ordinary attack can start, it is on screen and it
 * has a clear line of sight.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Doppleganger_Attack {
    char pad_00[0xC];
    float delay;                    /* 0x0C */
} Doppleganger_Attack;

typedef struct DopplegangerState {
    char pad_00[0x3D];
    unsigned char revealed;         /* 0x3D */
    char pad_3E[0x16];
    int phase;                      /* 0x54 */
    char pad_58[0x144];
    Doppleganger_Attack attack;     /* 0x19C */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_FireLaser {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Doppleganger_FireLaser;

extern const VEC3 D_L19_002BA4D0;

extern int CanAttack__19Doppleganger_Attack(const Doppleganger_Attack *attack);
extern int CanActivate__22FireProjectileWithTurn(Doppleganger_FireLaser *self);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern int BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(Moby *moby, const VEC3 *offset, int flag);

static __inline__ int HasLineOfSight(Moby *moby)
{
    return BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(moby, &D_L19_002BA4D0, 0) != 0;
}

unsigned char CanActivate__22Doppleganger_FireLaser(Doppleganger_FireLaser *self)
{
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;
    long long canActivate = 0;

    if (state->revealed && CanAttack__19Doppleganger_Attack(&state->attack)
        && CanActivate__22FireProjectileWithTurn(self) && state->phase == 3
        && GU_IsOnScreen__FPC4VEC3(&moby->pos))
        canActivate = HasLineOfSight(moby);
    return canActivate;
}
