/* Update__19SuitDeactivateScenef -- 496 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps the player safe while a suit shuts down.  While there is no suit or its
 * animation is not over, the boss stays at the place the fight controller wants; then he
 * rises, and after twenty-five updates the camera and the controller go back to the
 * player.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 left;                  /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x38];
    Moby *controller;           /* 0x38 */
} KlunkParams;

typedef struct {
    char pad_00[0x20];
    int combatState;            /* 0x20 */
    char pad_24[0x58];
    int anim;                   /* 0x7C */
} KlunkState;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x6];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    KlunkParams *params;        /* 0x54 */
    KlunkState *state;          /* 0x58 */
    char pad_5C[0x8];
    int flags;                  /* 0x64 */
};

typedef struct {
    MATRIX4 camera;             /* 0x00 */
    float time;                 /* 0x40 */
} SceneData;

typedef struct {
    char pad_00[0xC];
    SceneData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct {
    int unk_00;
    StateContext *context;      /* 0x04 */
} SuitDeactivateScene;

extern Moby *FinalBossFightController_GetCurrentSuit__FP4Moby(Moby *controller);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int system, MATRIX4 *(*callback)(float *, float *, int, void *), void *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *context);
extern void PLAYER_SetInvulnerbilityTimer__Ff(float time);
extern MATRIX4 *FinalBossFightController_GetKlunkDesiredMatrix__FP4Moby(Moby *controller);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
    out->left.z = in->left.z;
    out->left.w = in->left.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void SetAnim(Moby *moby, int anim)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.125f, 0, 1, 0.0f);
}

static __inline__ void ReleaseCamera(Moby *controller)
{
    FinalBossFightController_GetCurrentSuit__FP4Moby(controller)->flags &= ~0x10;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    CONTROLLER_SetActiveContext__FUi(2);
}

void Update__19SuitDeactivateScenef(SuitDeactivateScene *self, float ticks)
{
    StateContext *context = self->context;
    Moby *moby = context->moby;
    SceneData *data = context->data;
    KlunkParams *params = moby->params;
    KlunkState *state = moby->state;
    Moby *suit;

    PLAYER_SetInvulnerbilityTimer__Ff(25.0f);
    suit = FinalBossFightController_GetCurrentSuit__FP4Moby(params->controller);
    if (suit != 0 && MOBY_GetMobyAnimTime__FPC4Moby(suit) + ticks * 1.5f >= MOBY_GetMobyAnimDuration__FPC4MobyUi(suit, MOBY_GetMobyAnim__FPC4Moby(suit))) {
        if (state->anim != 3) {
            SetAnim(moby, 3);
        }
        moby->matrix.pos.y += 15.0f * (1.0f / 25.0f);
        data->time += 1.0f / 25.0f;
        if (data->time >= 1.0f) {
            ReleaseCamera(params->controller);
        }
    } else {
        CopyMatrix(&moby->matrix, FinalBossFightController_GetKlunkDesiredMatrix__FP4Moby(params->controller));
    }
}
