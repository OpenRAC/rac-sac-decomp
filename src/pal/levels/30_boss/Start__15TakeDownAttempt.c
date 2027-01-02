/* Start__15TakeDownAttempt -- 928 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the take-down: puts the player and Klunk face to face, no further than
 * seven units from the arena center, starts their animations, the button prompt
 * and the camera, and marks the suit part involved. As in the retail code, the
 * direction is zeroed by memset before all of its used fields are written.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SuitPart {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} SuitPart;                         /* 0x20 */

typedef struct Suit {
    char pad_00[0x58];
    SuitPart *parts;                /* 0x58 */
} Suit;

typedef struct KlunkParams {
    char pad_00[0x34];
    Suit *suit;                     /* 0x34 */
    struct Moby *controller;        /* 0x38 */
} KlunkParams;

typedef struct KlunkState {
    char pad_00[0x7C];
    int anim;                       /* 0x7C */
    char pad_80[4];
    int part;                       /* 0x84 */
    char pad_88[0x1E];
    unsigned char skipPrompt;       /* 0xA6 */
} KlunkState;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[8];
    AnimState *anim;                /* 0x48 */
    char pad_4C[8];
    KlunkParams *params;            /* 0x54 */
    KlunkState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct ButtonConfig {
    int unk_00;                     /* 0x00 */
    float time;                     /* 0x04 */
} ButtonConfig;

typedef struct StealthTakeDownButtonData {
    char pad_00[0x60];
    unsigned char succeeded;        /* 0x60 */
    char pad_61[3];
    float timer;                    /* 0x64 */
} StealthTakeDownButtonData;

typedef struct StateMachine {
    char pad_00[0xC];
    StealthTakeDownButtonData *button; /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
} State;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int unk_3BC;                    /* 0x3BC */
    char pad_3C0[0x6F4];
    char states[0x204];             /* 0xAB4 */
    State takeDown;                 /* 0xCB8 */
} PLAYER;

struct KlunkCameraConfig;

typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern const ButtonConfig D_L30_00298C38;
extern const struct KlunkCameraConfig D_L30_00298C28;
extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float x);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void StealthTakeDownButtonData_Init__FP25StealthTakeDownButtonDataPCQ221StealthTakeDownConfig12ButtonConfig(
    StealthTakeDownButtonData *button, const ButtonConfig *config);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void SetActiveState__12StateMachineP5State(void *machine, State *state);
extern void Klunk_SyncToGround__FP4Moby(Moby *moby);
extern const VEC3 *FinalBossFightController_GetArenaCenterLocation__FP4Moby(Moby *controller);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(void *up, void *left, const VEC3 *forward);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void Klunk_SetupCamera__FPC17KlunkCameraConfig(const struct KlunkCameraConfig *config);

static __inline__ SuitPart *PartAt(Suit *suit, int index)
{
    return &suit->parts[index];
}

static __inline__ void Copy(void *dst, const void *src)
{
    VEC3 *out = (VEC3 *)dst;
    const VEC3 *in = (const VEC3 *)src;

    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void LookAt(MATRIX4 *matrix, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&matrix->right, &matrix->up, forward);
    Copy(&matrix->forward, forward);
}

static __inline__ float LengthXZ(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void PlayAnim(Moby *moby, int anim)
{
    moby->state->anim = anim;
    MOBY_SnapMobyAnim__FP4MobyUif(moby, anim, 0.0f);
}

static __inline__ VEC3 *Zero(VEC3 *v)
{
    memset(v, 0, sizeof(*v));
    return v;
}

void Start__15TakeDownAttempt(State *self)
{
    PLAYER *player = g_pActivePlayer.player;
    Moby *moby = self->machine->moby;
    KlunkParams *params = moby->params;
    KlunkState *state = moby->state;
    StealthTakeDownButtonData *button;
    const VEC3 *center;
    const VEC4 *origin;
    MATRIX4 matrix;
    float length;
    float distance;

    CONTROLLER_SetActiveContext__FUi(0x20);
    button = self->machine->button;
    StealthTakeDownButtonData_Init__FP25StealthTakeDownButtonDataPCQ221StealthTakeDownConfig12ButtonConfig(
        button, &D_L30_00298C38);
    PlayAnim(moby, 0x7A);
    moby->anim->speed = 0.7f;
    SetActiveState__12StateMachineP5State(player->states, &player->takeDown);
    player->unk_3BC = 0;
    MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
    Klunk_SyncToGround__FP4Moby(moby);
    center = FinalBossFightController_GetArenaCenterLocation__FP4Moby(params->controller);
    origin = &g_pActivePlayer.player->matrix.pos;
    {
        VEC3 dir;

        Zero(&dir);
        dir.x = origin->x - center->x;
        dir.z = origin->z - center->z;
        length = LengthXZ(&dir);
        if (length > 7.0f) {
            Scale(&dir, 1.0f / length);
            matrix.pos.x = center->x + dir.x * 7.0f;
            matrix.pos.z = center->z + dir.z * 7.0f;
            matrix.pos.y = origin->y;
        } else {
            Copy(&dir, &player->matrix.forward);
            Copy(&matrix.pos, origin);
        }
        LookAt(&moby->matrix, &dir);
        dir.x = -dir.x;
        dir.y = -dir.y;
        dir.z = -dir.z;
        LookAt(&matrix, &dir);
    }
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    matrix.pos.w = 1.0f;
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, &matrix);
    distance = ((int)(D_L30_00298C38.time * 25.0f) + 15.0f) * (2.4f * (1.0f / 25.0f));
    AddScaled(&moby->matrix.pos, &matrix.pos, &matrix.forward, distance);
    button->succeeded = 0;
    Klunk_SetupCamera__FPC17KlunkCameraConfig(&D_L30_00298C28);
    if (params->suit) {
        SuitPart *part = PartAt(params->suit, state->part);

        part->flags |= 0x10;
    }
    moby->flags |= 0x800;
    if (state->skipPrompt) {
        state->skipPrompt = 0;
        button->timer = 0.0f;
    } else {
        button->timer = 1.0f;
    }
}
