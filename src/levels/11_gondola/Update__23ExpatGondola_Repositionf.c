/* Update__23ExpatGondola_Repositionf -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Strafes to the navigation point and breaks what the expat runs into. At the edge of the
 * gondola it turns to a point ahead, or takes a new point or the next state while the
 * last such turn is recent. The attack delay ends when the point is reached.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Moby;

typedef struct State {
    char pad_00[0x2C];
} State;

typedef struct ExpatData {
    char pad_00[0x58];
    char navigate[0x38];            /* 0x58 */
    float unk_90;                   /* 0x90 */
    float attackDelay;              /* 0x94 */
    char pad_98[8];
    VEC2 strafe;                    /* 0xA0 */
    char pad_A8[0x48];
    struct Moby *gondola;           /* 0xF0 */
    char pad_F4[0x90];
    State nextState;                /* 0x184 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    int *timer;                     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_Reposition {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_Reposition;

struct NavigateParams;

extern const struct NavigateParams *ExpatShared_GetNavParamsStrafe__Fv(void);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(void *navigate, VEC3 *pos,
    VEC2 *strafe, const struct NavigateParams *params, unsigned int flags);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height,
                                                 unsigned int flags);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int clamp);
extern void ExpatGondola_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void CalcNavPoint__23ExpatGondola_RepositionP4Moby(ExpatGondola_Reposition *self, Moby *moby);
extern void ExpatShared_UpdateStrafeAnimations__FP4MobyP4VEC2(Moby *moby, VEC2 *strafe);

static __inline__ void AddScaled(VEC4 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Update__23ExpatGondola_Repositionf(ExpatGondola_Reposition *self, float dt)
{
    Moby *moby = self->machine->moby;
    int *timer = self->machine->timer;
    ExpatData *data = moby->data;
    int moving;

    moving = Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(data->navigate, &moby->pos,
        &data->strafe, ExpatShared_GetNavParamsStrafe__Fv(), 0);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
    if (*timer != 0)
        (*timer)--;
    if (data->gondola != 0 && !Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(data->gondola, &moby->pos, 1)) {
        if (*timer == 0) {
            VEC4 point;

            AddScaled(&point, &moby->pos, &moby->forward, 3.0f);
            point.w = 1.0f;
            ExpatGondola_SetNavPoint__FP4MobyP4VEC4(moby, &point);
            *timer = 60;
        } else if (data->unk_90 != 0.0f) {
            SetActiveState__12StateMachineP5State(self->machine, &data->nextState);
        } else {
            CalcNavPoint__23ExpatGondola_RepositionP4Moby(self, moby);
        }
    }
    if (!moving)
        data->attackDelay = 0.0f;
    ExpatShared_UpdateStrafeAnimations__FP4MobyP4VEC2(moby, &data->strafe);
}
