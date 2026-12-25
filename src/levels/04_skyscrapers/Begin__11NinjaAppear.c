/* Begin__11NinjaAppear -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the alert to threat level 3 when the ninja appears and starts the
 * animation of the state.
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

typedef struct NinjaAppear {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaAppear;

extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(struct Moby *target, struct Moby *moby, Alert_Data *alert, int level, const VEC3 *pos);
extern void Begin__13BasicPlayAnim(NinjaAppear *self);

void Begin__11NinjaAppear(NinjaAppear *self)
{
    Moby *moby = self->machine->moby;

    Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(moby->params->alertMoby, moby, &moby->state->alert, 3, 0);
    Begin__13BasicPlayAnim(self);
}
