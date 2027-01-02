/* KudzuScene_Update__FP4Mobyf -- 2996 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the Kudzu cutscene: the cameras track their targets, the player is launched to the
 * landing point, and control returns to the player when the scene ends.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct AXIS {
    VEC3 v;
    float w;                    /* 0x0C */
} AXIS;

typedef struct MATRIX4 {
    AXIS right;                 /* 0x00 */
    AXIS up;                    /* 0x10 */
    AXIS forward;               /* 0x20 */
    AXIS pos;                   /* 0x30 */
} MATRIX4;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} AnimState;

typedef struct Part {
    struct Moby *moby;          /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} Part;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[5];
    unsigned char state;        /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47;
    AnimState *anim;            /* 0x48 */
    char pad_4C[8];
    struct SceneData *data;     /* 0x54 */
    Part *parts;                /* 0x58 */
    char pad_5C[8];
    int flags;                  /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
} Moby;

typedef struct SceneData {
    MATRIX4 *camera;            /* 0x00 */
    Moby *kudzu;                /* 0x04 */
    int unk_08;
    MATRIX4 *introCamera;       /* 0x0C */
    Moby *introTarget;          /* 0x10 */
    Moby *landing;              /* 0x14 */
    float jumpHeight;           /* 0x18 */
} SceneData;

typedef struct State {
    char pad_00[4];
} State;

typedef struct StateMachine {
    char pad_00[0xDC];
} StateMachine;

typedef struct PLAYER {
    MATRIX4 matrix;             /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x854];
    StateMachine machine;       /* 0xAB8 */
    State sceneState;           /* 0xB94 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern const VEC3 G_UpVector;
extern float g_qwark_jump_gravity;
extern ActivePlayer g_pActivePlayer;
extern int D_L23_0020C584;
extern float sqrtf(float x);
extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_Reset__Fv(void);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void KudzuHelp_PlayNunSaveMessage__Fv(void);
extern void QWARK_Launch__FP5QWARKPC4VEC3T1(PLAYER *qwark, const VEC3 *velocity, const VEC3 *direction);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        Scale(v, 1.0f / sqrtf(square));
    }
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const AXIS *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right.v, up, &forward->v);
    m->right.w = 0.0f;
    Normalize(&m->right.v);
    Cross(&m->up.v, &m->forward.v, &m->right.v);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    Sub(&m->forward.v, target, &m->pos.v);
    Normalize(&m->forward.v);
    BuildBasis(m, &m->forward, up);
}

static __inline__ Part *PartAt(Part *parts, unsigned int i)
{
    return &parts[i];
}

void KudzuScene_Update__FP4Mobyf(Moby *self, float dt)
{
    SceneData *data = self->data;

    if (self->state == 0) {
        return;
    }
    if (self->state == 1) {
        PLAYER_SetInvulnerbilityTimer__Ff(1.0f);
        if (self->phase == 4) {
            LookAt(data->introCamera, &data->introTarget->matrix.pos.v, &G_UpVector);
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                PLAYER *player;

                LookAt(data->camera, &g_pActivePlayer.player->matrix.pos.v, &G_UpVector);
                self->phase = 1;
                self->timer = 0.0f;
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                    CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, data->camera);
                player = g_pActivePlayer.player;
                SetActiveState__12StateMachineP5State(&player->machine, &player->sceneState);
                MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0x12, 0.0f);
                player->moby->anim->speed = 0.1f;
                KudzuHelp_PlayNunSaveMessage__Fv();
            }
        } else if (self->phase == 1) {
            LookAt(data->camera, &g_pActivePlayer.player->matrix.pos.v, &G_UpVector);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(g_pActivePlayer.player->moby, 1)) {
                PLAYER *player = g_pActivePlayer.player;
                VEC3 velocity;
                VEC3 delta;
                float height;
                float gravity;
                float riseTime;
                float fallTime;
                float rate;

                SetActiveState__12StateMachineP5State(&player->machine, 0);
                Sub(&delta, &data->landing->matrix.pos.v, &player->matrix.pos.v);
                gravity = g_qwark_jump_gravity;
                height = delta.y + data->jumpHeight;
                riseTime = sqrtf(2.0f * height / gravity);
                fallTime = sqrtf(2.0f * data->jumpHeight / gravity);
                velocity.y = gravity * riseTime;
                rate = 1.0f / (riseTime + fallTime);
                velocity.x = rate * delta.x;
                velocity.z = rate * delta.z;
                QWARK_Launch__FP5QWARKPC4VEC3T1(player, &velocity, &data->landing->matrix.forward.v);
                self->phase = 3;
                self->timer = 0.0f;
            }
        } else if (self->phase == 3) {
            LookAt(data->camera, &g_pActivePlayer.player->matrix.pos.v, &G_UpVector);
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.0f) {
                Moby *kudzu = data->kudzu;

                if (kudzu != 0) {
                    Part *parts = kudzu->parts;
                    unsigned int i;

                    for (i = 0; i < 12; i++) {
                        if (PartAt(parts, i)->moby != 0) {
                            PartAt(kudzu->parts, i)->flags &= ~8;
                            PartAt(parts, i)->moby->flags &= ~0x800;
                        }
                    }
                }
                D_L23_0020C584 = 0;
                CONTROLLER_SetActiveContext__FUi(2);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                    CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                CAMDRIVER_Reset__Fv();
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
    }
}
