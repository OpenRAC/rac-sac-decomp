/* Lvl01Timing01_Update__FP4Mobyf -- 1560 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Swings the laser field of the first timing section, lights the beams only while
 * the camera is in their part of the room, hands over to the button controller and
 * follows the player with the camera until the sequence is over.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

/* One beam of the field. */
typedef struct SecurityLaserBeam {
    char pad_00[0x5C];
    unsigned char active;           /* 0x5C */
    char pad_5D[0x5F];
    unsigned char startBurstActive; /* 0xBC */
    char pad_BD[0x33];
    unsigned char endBurstActive;   /* 0xF0 */
    char pad_F1[0x23];
} SecurityLaserBeam;

typedef struct Timing01State {
    SecurityLaserBeam lasers[4];    /* 0x000 */
    float successTime;              /* 0x450 */
} Timing01State;

typedef struct Timing01Params {
    struct Moby *controller;         /* 0x00 */
    struct Moby *trigger;            /* 0x04 */
    void *curve;                     /* 0x08 */
    struct Moby *previousController; /* 0x0C */
    unsigned char section;           /* 0x10 */
} Timing01Params;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0xD];
    Timing01Params *params; /* 0x54 */
    Timing01State *state;   /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;     /* 0x64 */
    char pad_68[0x8];
    float angle;            /* 0x70 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x00 */
} PLAYER;

typedef struct TimedButtonControllerSectionInfo {
    char pad_00[0x1C];
} TimedButtonControllerSectionInfo;

typedef struct SectionInput {
    int field_00;
    int field_04;
} SectionInput;

struct DRAW_RenderContext;
struct DustyLaserConfig;
struct SecurityLaserBeamConfig;
struct SecurityLaserEndBurstConfig;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_AtVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_UpVector;
extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern const struct SecurityLaserBeamConfig G_securityLaserBeamDefaultConfig;
extern const struct SecurityLaserEndBurstConfig G_securityLaserBeamDefaultBurstConfig;
extern const TimedButtonControllerSectionInfo D_L02_00249978[];
extern const int D_L02_002499B0[];
extern const struct DustyLaserConfig D_L02_002499B8;
extern const SectionInput g_l1ts_input_sequences[];

extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const struct DRAW_RenderContext *context, void *arg), void *arg, unsigned int priority);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(SecurityLaserBeam *beam, const struct DustyLaserConfig *dust, const struct SecurityLaserBeamConfig *config, const struct SecurityLaserEndBurstConfig *burst);
extern void Lvl01Timing01_UpdateLaserField__FP4MobyPC4VEC3T1(Moby *self, const VEC3 *at, const VEC3 *left);
extern void Lvl01Timing01_SetCameraPos__FP4MobyPC4VEC4(Moby *self, const VEC4 *target);
extern void Lvl01Timing01_DrawBursts__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *arg);
extern int Lvl01TimingController_ShouldActivate__FP4Moby(Moby *moby);
extern int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *from, Moby *to, const TimedButtonControllerSectionInfo *section, const SectionInput *inputs, unsigned char numInputs);
extern void Lvl01TimingController_DrawClankButtFire__FP4Mobyb(Moby *moby, int on);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern int TimedButtonController_InputSequenceFinished__FP4Moby(Moby *moby);

/* Brings an angle back into the range of one turn. */
static __inline__ float WrapAngle(float angle)
{
    float wrapped = fmodf(angle, 6.28318548f);

    if (wrapped < 0.0f) {
        wrapped += 6.28318548f;
    }
    return wrapped;
}

static __inline__ const VEC4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? (const VEC4 *)g_cam_worldMat : 0;
}

static __inline__ int IsFinished(const Moby *controller)
{
    return controller->mode == 6;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

#define SET_FIELD_ACTIVE(state, value) \
    do { \
        SecurityLaserBeam *beam = (state)->lasers; \
        do { \
            beam->active = (value); \
            beam->startBurstActive = (value); \
            beam->endBurstActive = (value); \
            beam++; \
        } while (beam < &(state)->lasers[4]); \
    } while (0)

void Lvl01Timing01_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    Timing01Params *params = self->params;
    Timing01State *state = self->state;
    Moby *controller = params->controller;

    if (TimedButtonController_DidPlayerSucceed__FP4Moby(controller) == 1) {
        self->angle += 0.155f;
    } else {
        self->angle += 0.14f;
    }
    self->angle = WrapAngle(self->angle);

    if (self->mode == 0) {
        unsigned int i;
        const struct DustyLaserConfig *dust;

        Lvl01Timing01_UpdateLaserField__FP4MobyPC4VEC3T1(self, &G_AtVector, &G_LeftVector);
        dust = &D_L02_002499B8;
        for (i = 0; i < 4; i++) {
            SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(&state->lasers[i], dust, &G_securityLaserBeamDefaultConfig, &G_securityLaserBeamDefaultBurstConfig);
        }
        self->mode = 1;
    }

    if (self->mode == 1) {
        const VEC4 *camera = GetCameraMatrix();
        const VEC4 *pos = &camera[3];

        if (camera != 0 && (pos->x > 30.0f || pos->z < 30.0f)) {
            if (!state->lasers[0].active) {
                SET_FIELD_ACTIVE(state, 1);
            }
        } else if (state->lasers[0].active) {
            SET_FIELD_ACTIVE(state, 0);
        }
        if ((params->trigger != 0 && !(params->trigger->flags & 1))
            || (params->previousController != 0 && IsFinished(params->previousController))
            || Lvl01TimingController_ShouldActivate__FP4Moby(controller)) {
            const VEC4 *target = &controller->matrix.pos;
            int first;

            self->angle = 0.0f;
            first = D_L02_002499B0[params->section];
            Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                params->previousController, controller, &D_L02_00249978[params->section],
                &g_l1ts_input_sequences[first], first);
            Lvl01Timing01_SetCameraPos__FP4MobyPC4VEC4(self, target);
            LookAt(&self->matrix, target, &G_UpVector);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            self->phase = 0;
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(Lvl01Timing01_DrawBursts__FPC18DRAW_RenderContextPv, self, 0);
        if (self->phase == 0) {
            self->phase = 1;
        } else if (self->phase == 1) {
            Lvl01Timing01_SetCameraPos__FP4MobyPC4VEC4(self, &g_pActivePlayer->matrix.pos);
            self->phase = 2;
            state->successTime = 0.0f;
        } else if (self->phase == 2) {
            Lvl01Timing01_SetCameraPos__FP4MobyPC4VEC4(self, &g_pActivePlayer->matrix.pos);
            if (TimedButtonController_DidPlayerSucceed__FP4Moby(controller) == 1 && TimedButtonController_InputSequenceFinished__FP4Moby(controller)) {
                state->successTime += 1.0f / 25.0f;
                if (state->successTime >= 3.6f) {
                    Lvl01TimingController_DrawClankButtFire__FP4Mobyb(controller, 1);
                }
            }
            if (IsFinished(controller)) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
        }
    }
    Lvl01Timing01_UpdateLaserField__FP4MobyPC4VEC3T1(self, &G_AtVector, &G_LeftVector);
}
