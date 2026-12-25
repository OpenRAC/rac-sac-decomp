/* GetDesiredState__14NinjaClimbRoof -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the climb until its animation is done, then raises the alert to its
 * third level and goes on to the ninja's state at 0xC4.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Alert_Data {
    char pad_00[0x4];
} Alert_Data;

typedef struct NinjaParams {
    char pad_00[0x34];
    struct Moby *alertMoby;                 /* 0x34 */
} NinjaParams;

typedef struct NinjaState {
    char pad_00[0x34];
    Alert_Data alert;                       /* 0x34 */
    char pad_38[0x8C];
    char state_C4[0x4];                     /* 0xC4 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x54];
    NinjaParams *params;                    /* 0x54 */
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    void *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaClimbRoof {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaClimbRoof;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(struct Moby *target, struct Moby *moby, Alert_Data *alert, int level, const VEC3 *pos);

void *GetDesiredState__14NinjaClimbRoof(NinjaClimbRoof *self)
{
    Moby *moby = self->machine->moby;
    NinjaParams *params = moby->params;
    NinjaState *state = moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertMoby, moby, &state->alert, 3, 0);
        return &state->state_C4;
    }
    return self;
}
