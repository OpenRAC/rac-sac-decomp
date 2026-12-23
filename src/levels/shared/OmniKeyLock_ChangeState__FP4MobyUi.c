/* OmniKeyLock_ChangeState__FP4MobyUi -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the entry actions of a new omni-key lock state (placing the player and
 * the key, starting the minigame, moving the camera) and stores the state.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4 __attribute__((aligned(16)));

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SoundHandle {
    unsigned int id;
} SoundHandle;

typedef struct State {
    int unk_00;
} State;

typedef struct StateMachine {
    int unk_00;
} StateMachine;

typedef struct OmniKeyLockItem {
    int unk_00;
} OmniKeyLockItem;

struct Moby;

typedef struct LockParams {
    struct Moby *controller; /* 0x00 */
    char pad_04[4];
    MATRIX4 *cameraMatrix; /* 0x08 */
} LockParams;

typedef struct LockState {
    char pad_00[8];
    struct Moby *key; /* 0x08 */
    char pad_0C[4];
    OmniKeyLockItem item; /* 0x10 */
} LockState;

typedef struct AnimState {
    char pad_00[0x10];
    float speed; /* 0x10 */
} AnimState;

typedef struct Moby {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC3 pos;     /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode; /* 0x45 */
    char pad_46[2];
    AnimState *anim; /* 0x48 */
    char pad_4C[0x54 - 0x4C];
    LockParams *params; /* 0x54 */
    LockState *state;   /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    int target; /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward; /* 0x020 */
    char pad_02C[0x260 - 0x2C];
    Moby *moby; /* 0x260 */
    char pad_264[0x3BC - 0x264];
    int anim; /* 0x3BC */
    char pad_3C0[0xAB4 - 0x3C0];
    StateMachine states; /* 0xAB4 */
    char pad_AB8[0xCB8 - 0xAB8];
    State stateLocked; /* 0xCB8 */
    char pad_CBC[0xD40 - 0xCBC];
    StateMachine gadgetStates; /* 0xD40 */
    char pad_D44[0xD54 - 0xD44];
    State gadgetIdle; /* 0xD54 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC4 D_L04_002CDFA0;
extern SoundHandle D_L04_003D1510;

extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);
extern void PLAYER_SetDirection__FPC4VEC3P6PLAYER(const VEC3 *direction, PLAYER *player);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const void *m, int n);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void Spawn__15OmniKeyLockItemP4MobyT1(OmniKeyLockItem *self, Moby *lock, Moby *owner);
extern void OmniKeyController_StartMinigame__FP4Moby(Moby *controller);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *data);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
    int id, MATRIX4 *(*callback)(float *, float *, int, void *), void *data);
extern void PLAYER_SetInvulnerbilityTimer__FP6PLAYERf(PLAYER *player, float time);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol,
    float pitch, int b, float dist, unsigned char c, int d);
extern void OmniKeyLock_DefaultCamera__FP4MobyPC4VEC3b(Moby *self, const VEC3 *direction, int snap);

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void PlayPlayerAnim(PLAYER *player, int anim, float blend, float start)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, start);
    player->moby->anim->speed = 1.0f;
}

void OmniKeyLock_ChangeState__FP4MobyUi(Moby *self, unsigned int newState)
{
    PLAYER *player = g_pActivePlayer;
    LockParams *params = self->params;
    LockState *state = self->state;

    switch (newState) {
    case 1: {
        VEC4 pos;
        VEC3 dir;
        float start = 0.0f;

        CONTROLLER_SetActiveContext__FUi(0x400);
        SetActiveState__12StateMachineP5State(&player->states, &player->stateLocked);
        SetActiveState__12StateMachineP5State(&player->gadgetStates, &player->gadgetIdle);
        PlayPlayerAnim(player, 0x9E, 0.2f, start);
        PLAYER_SetPosition__FPC4VEC3(&self->pos);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, self, &D_L04_002CDFA0);
        PLAYER_SetPosition__FPC4VEC3((VEC3 *)&pos);
        Negate(&dir, (VEC3 *)&self->up);
        PLAYER_SetDirection__FPC4VEC3P6PLAYER(&dir, player);
        state->key = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x7E4002F2, 0x7E4002F2, player, 0);
        MOBY_SnapMobyAnim__FP4MobyUif(state->key, 1, start);
        Spawn__15OmniKeyLockItemP4MobyT1(&state->item, self, player->moby);
        break;
    }
    case 2:
        OmniKeyController_StartMinigame__FP4Moby(params->controller);
        break;
    case 3:
        CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->cameraMatrix);
        self->target = 0;
        break;
    case 5: {
        float start = 0.0f;

        CONTROLLER_SetActiveContext__FUi(0x400);
        PlayPlayerAnim(player, 0x9F, 0.2f, start);
        PLAYER_SetInvulnerbilityTimer__FP6PLAYERf(player, 4.0f);
        MOBY_SnapMobyAnim__FP4MobyUif(state->key, 2, start);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L04_003D1510, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    }
    case 6:
        SetActiveState__12StateMachineP5State(&player->states, 0);
        CONTROLLER_SetActiveContext__FUi(2);
        OmniKeyLock_DefaultCamera__FP4MobyPC4VEC3b(self, &player->forward, 0);
        break;
    }
    self->mode = newState;
}
