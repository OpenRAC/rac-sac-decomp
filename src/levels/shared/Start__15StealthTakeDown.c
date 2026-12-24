/* Start__15StealthTakeDown -- 736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the take-down: plays the animation at a speed that depends on the
 * difficulty, prepares the button prompts, turns the player towards the
 * victim and sets up the camera. As in the retail code, the forward row of the
 * copied matrix is stored and then overwritten with the new direction.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct AnimState {
    char pad_00[0x10];
    float rate;                 /* 0x10 */
} AnimState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x48 - 0x40];
    AnimState *anim;            /* 0x48 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;             /* 0x000 */
    char pad_040[0x98 - 0x40];
    unsigned int buttons;       /* 0x098 */
    char pad_09C[0x260 - 0x9C];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x3BC - 0x264];
    unsigned int anim;          /* 0x3BC */
    char pad_3C0[0xD40 - 0x3C0];
    char states[0x14];          /* 0xD40 */
    char idleState[0x1154 - 0xD54]; /* 0xD54 */
    char animTranslator[4];     /* 0x1154 */
} PLAYER;

typedef struct GlobalVars {
    char pad_000[0xEE9];
    unsigned char difficulty;   /* 0xEE9 */
} GlobalVars;

typedef struct StealthTakeDownData {
    char pad_00[0x0C];
    char buttons[4];            /* 0x0C */
} StealthTakeDownData;

typedef struct StateMachine {
    char pad_00[0x0C];
    StealthTakeDownData *data;  /* 0x0C */
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct StealthTakeDownConfig {
    char pad_00[0x20];
    unsigned int anim;          /* 0x20 */
    float animRate;             /* 0x24 */
} StealthTakeDownConfig;

typedef struct StealthTakeDown {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x0C - 0x08];
    StealthTakeDownConfig *config; /* 0x0C */
    Moby *target;               /* 0x10 */
} StealthTakeDown;

extern GlobalVars *pGV;
extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern void HUDHELP_Hide__Fv(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void AnimTranslator_Start__FP14AnimTranslatorb(void *translator, int restart);
extern void StealthTakeDownButtonData_Init__FP25StealthTakeDownButtonDataPCQ221StealthTakeDownConfig12ButtonConfig(
    void *data, const void *config);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(
    VEC4 *right, VEC4 *up, const VEC4 *forward, const VEC4 *upHint, const VEC4 *rightHint);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void SetupCamera__15StealthTakeDown(StealthTakeDown *self);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float MaxOf(float a, float b)
{
    return *Max(&a, &b);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeOr(VEC4 *v, const VEC4 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        scale = 1.0f / sqrtf(lengthSq);
        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

static __inline__ void CopyVector(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ VEC4 *Forward(MATRIX4 *m)
{
    return &m->forward;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->right, &m->up, forward, &m->up, &m->right);
    CopyVector(Forward(m), forward);
}

static __inline__ void PlayAnim(PLAYER *player, unsigned int anim)
{
    player->anim = anim;
    MOBY_SnapMobyAnim__FP4MobyUif(player->moby, anim, 0.0f);
    AnimTranslator_Start__FP14AnimTranslatorb(player->animTranslator, 1);
}

void Start__15StealthTakeDown(StealthTakeDown *self)
{
    PLAYER *player;
    MATRIX4 matrix;
    float rate;

    HUDHELP_Hide__Fv();
    player = self->machine->player;
    PlayAnim(player, self->config->anim);
    rate = MaxOf(0.0f, (pGV->difficulty - 2) * 0.125f) * -0.3333333f + 1.0f;
    player->moby->anim->rate = self->config->animRate * rate;
    self->target->anim->rate = self->config->animRate * rate;
    StealthTakeDownButtonData_Init__FP25StealthTakeDownButtonDataPCQ221StealthTakeDownConfig12ButtonConfig(
        self->machine->data->buttons, self->config);
    CopyMatrix(&matrix, &player->matrix);
    Subtract(&matrix.forward, &self->target->matrix.pos, &g_pActivePlayer->matrix.pos);
    NormalizeOr(&matrix.forward, &player->matrix.forward);
    BuildBasis(&matrix, Forward(&matrix));
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
    SetupCamera__15StealthTakeDown(self);
    player->buttons &= ~0x20;
    CONTROLLER_SetActiveContext__FUi(0x20);
    SetActiveState__12StateMachineP5State(player->states, player->idleState);
}
