/* CanActivate__11PirateAlert -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the pirate can start its alert: it was not done yet, the pirate
 * has a target and this target stands inside the alert trigger.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

typedef struct PirateState {
    char pad_00[0x28];
    struct Moby *alertTrigger;      /* 0x28 */
    char pad_2C[8];
    unsigned int targetId;          /* 0x34 */
} PirateState;

typedef struct Moby {
    char pad_00[0x58];
    PirateState *state;             /* 0x58 */
    struct Moby *target;            /* 0x5C */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct PirateAlert {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    int finished;                   /* 0x0C */
} PirateAlert;

extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int id);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *trigger, const VEC3 *point);

static __inline__ int IsInside(const Moby *trigger, const VEC3 *point)
{
    return TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(trigger, point) != 0;
}

unsigned char CanActivate__11PirateAlert(PirateAlert *self)
{
    Moby *moby = self->machine->moby;
    PirateState *state = moby->state;
    long long canActivate = 0;

    if (!self->finished && moby->target)
        canActivate = IsInside(state->alertTrigger, ENEMYTARGET_GetTargetPos__FUi(state->targetId));
    return canActivate;
}
