/* Update__15JOAT_Repositionf -- 1172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the enemy into the range of its coming attack: closer, away, or sideways around the
 * target when the distance is right. While the state is enabled it also turns to the target,
 * decides when the attack may start, and throws cards in the meantime.
 * The results of the calls that set the navigation target, that move the enemy and that turn
 * it are not used.
 */

typedef struct VEC2 {
    float x;                                    /* 0x0 */
    float y;                                    /* 0x4 */
} VEC2;

typedef struct VEC3 {
    float x;                                    /* 0x0 */
    float y;                                    /* 0x4 */
    float z;                                    /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x;                                    /* 0x0 */
    float y;                                    /* 0x4 */
    float z;                                    /* 0x8 */
    float w;                                    /* 0xC */
} VEC4;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex;                   /* 0x2A4 */
} PLAYER;

typedef struct Navigate {
    char pad_00[0x8];
    float turnSpeed;                            /* 0x08 */
    float turnAngle;                            /* 0x0C */
} Navigate;

typedef struct NavigateParams NavigateParams;
typedef struct SpringParams SpringParams;

typedef struct StateMethod {
    short delta;                                /* 0x0 */
    short index;                                /* 0x2 */
    int (*call)(void *self);                    /* 0x4 */
} StateMethod;

typedef struct StateVtable {
    StateMethod unk_00[2];                      /* 0x00 */
    StateMethod canActivate;                    /* 0x10 */
} StateVtable;

typedef struct State {
    void *next;                                 /* 0x00 */
    struct StateContext *context;               /* 0x04 */
    const struct StateVtable *vtable;           /* 0x08 */
    unsigned char enabled;                      /* 0x0C */
} State;

typedef struct CardShoot {
    State base;                                 /* 0x00 */
} CardShoot;

typedef struct StateMachine {
    State *first;                               /* 0x00 */
    State *current;                             /* 0x04 */
} StateMachine;

typedef struct JoatState {
    char pad_000[0x20];
    State *nextAttack;                          /* 0x020 */
    char pad_024[0x8];
    VEC2 strafe;                                /* 0x02C */
    char pad_034[0x10];
    int attackWindow;                           /* 0x044 */
    int attackDelay;                            /* 0x048 */
    char pad_04C[0x48];
    CardShoot cardShoot;                        /* 0x094 */
    char pad_0A4[0x68];
    StateMachine upperBody;                     /* 0x10C */
    char pad_114[0xC];
    int anim;                                   /* 0x120 */
} JoatState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                                   /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;                         /* 0x54 */
    JoatState *state;                           /* 0x58 */
} Moby;

typedef struct JoatMove {
    int move;                                   /* 0x00 */
    int range;                                  /* 0x04 */
    float wait;                                 /* 0x08 */
    unsigned char ready;                        /* 0x0C */
    int punchDelay;                             /* 0x10 */
} JoatMove;

typedef struct StateContext {
    char pad_00[0xC];
    JoatMove *move;                             /* 0x0C */
    Moby *moby;                                 /* 0x10 */
} StateContext;

typedef struct JOAT_Reposition {
    void *next;                                 /* 0x00 */
    StateContext *context;                      /* 0x04 */
    const void *vtable;                         /* 0x08 */
    unsigned char enabled;                      /* 0x0C */
} JOAT_Reposition;

extern PLAYER *g_pActivePlayer;
extern const SpringParams D_L11_002C5BC8;
extern const NavigateParams D_L11_002C5BE0;
extern const NavigateParams D_L11_002C5C10;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int index, const VEC4 *pos, VEC2 *dir);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int IsInAttkRange__15JOAT_Reposition(JOAT_Reposition *self);
extern void SetMoveState__15JOAT_Reposition19JackOfAllTradesMove(JOAT_Reposition *self, int move);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *navigate, const VEC4 *pos, int now, float radius);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC4 *pos, int now);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(Navigate *navigate, VEC4 *pos, VEC2 *velocity, const NavigateParams *params, unsigned int flags);
extern int Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif(Navigate *navigate, Moby *matrix, const NavigateParams *params, unsigned int flags, float scale);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern int CanActivatePlayerDist__9CardShoot(CardShoot *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void JackOfAllTrades_UpdateMoveAnim__FP4Moby19JackOfAllTradesMove(Moby *moby, int move);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ int IsStrafingRight(int move)
{
    if (move == 1)
        return 1;
    return 0;
}

static __inline__ int IsSet(unsigned char value)
{
    return value;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void Offset(VEC4 *out, const VEC4 *pos, float x, float z)
{
    out->x = pos->x + x;
    out->z = pos->z + z;
}

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void Rotate(VEC2 *out, const VEC2 *in, float angle)
{
    float cosine = cosf(angle);
    float sine = SinFromCos(angle, cosine);

    out->x = in->x * cosine + in->y * sine;
    out->y = in->x * -sine + in->y * cosine;
}

void Update__15JOAT_Repositionf(JOAT_Reposition *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    JoatMove *move = self->context->move;
    Moby *moby = self->context->moby;
    JoatState *state = moby->state;
    Navigate *navigate = moby->navigate;
    VEC2 dir;
    float distance;

    move->punchDelay--;
    if (self->enabled)
        state->attackDelay--;
    if (state->anim == 7 && !MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        return;
    distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(player->targetIndex, &moby->pos, &dir);
    move->range = IsInAttkRange__15JOAT_Reposition(self);
    if (move->range == 0) {
        if (IsSet(!IsStrafingRight(move->move) && move->move != 2))
            SetMoveState__15JOAT_Reposition19JackOfAllTradesMove(self, RandomInt(2) == 1 ? 1 : 2);
        {
            VEC2 side;
            VEC4 pos;
            VEC3 *target;
            float sign = -1.0f;
            float circle;

            if (move->move == 1)
                sign = 1.0f;
            circle = distance * 3.14159274f * distance;
            Rotate(&side, &dir, 1.0f / circle * 6.28318548f * sign);
            target = ENEMYTARGET_GetTargetPos__FUi(player->targetIndex);
            pos.x = target->x + side.x * -distance;
            pos.z = target->z + side.y * -distance;
            pos.y = moby->pos.y;
            pos.w = 1.0f;
            if (Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(navigate, &pos, 0, 0.75f))
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 0);
            else
                SetMoveState__15JOAT_Reposition19JackOfAllTradesMove(self, move->move == 1 ? 2 : 1);
            Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(navigate, &moby->pos, &state->strafe, &D_L11_002C5C10, 0);
        }
    } else {
        VEC4 pos;

        pos.y = moby->pos.y;
        pos.w = 1.0f;
        if (move->range == 2) {
            Offset(&pos, &moby->pos, dir.x, dir.y);
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 1);
            Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif(navigate, moby, &D_L11_002C5BE0, 8, 0.6f);
            SetMoveState__15JOAT_Reposition19JackOfAllTradesMove(self, 4);
        } else {
            Offset(&pos, &moby->pos, -dir.x, -dir.y);
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 1);
            Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif(navigate, moby, &D_L11_002C5BE0, 0x88, 0.6f);
            SetMoveState__15JOAT_Reposition19JackOfAllTradesMove(self, 5);
        }
    }
    if (self->enabled) {
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle,
            ENEMYTARGET_GetTargetPos__FUi(player->targetIndex), &D_L11_002C5BC8);
        if (--state->attackDelay <= 0)
            move->ready = 1;
        else if (state->attackDelay < state->attackWindow)
            move->ready = state->nextAttack->vtable->canActivate.call((char *)state->nextAttack + state->nextAttack->vtable->canActivate.delta);
        if (!move->ready) {
            if (CanActivatePlayerDist__9CardShoot(&state->cardShoot))
                SetActiveState__12StateMachineP5State(&state->upperBody, &state->cardShoot.base);
        }
    }
    JackOfAllTrades_UpdateMoveAnim__FP4Moby19JackOfAllTradesMove(moby, move->move);
    MOBY_Moved__FP4Moby(moby);
}
