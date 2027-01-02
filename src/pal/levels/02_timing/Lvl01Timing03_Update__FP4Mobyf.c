/* Lvl01Timing03_Update__FP4Mobyf -- 616 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the third timing section: starts its laser beams, shows them only while the
 * camera is near, hands over to its button controller and ends with it.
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
    char pad_BD[0x3];
    VEC3 start;                     /* 0xC0 */
    VEC3 end;                       /* 0xCC */
    char pad_D8[0x18];
    unsigned char endBurstActive;   /* 0xF0 */
    char pad_F1[0x23];
} SecurityLaserBeam;

typedef struct Timing03State {
    SecurityLaserBeam lasers[4];    /* 0x000 */
    float successTime;              /* 0x450 */
} Timing03State;

typedef struct Timing03Params {
    struct Moby *previousController; /* 0x00 */
    struct Moby *controller;        /* 0x04 */
} Timing03Params;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;     /* 0x45 */
    char pad_46[0xE];
    Timing03Params *params; /* 0x54 */
    Timing03State *state;   /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;     /* 0x64 */
} Moby;

struct DRAW_RenderContext;
struct DustyLaserConfig;
struct SecurityLaserBeamConfig;
struct SecurityLaserEndBurstConfig;
struct TimedButtonControllerSectionInfo;
struct SectionInput;

extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern const struct SecurityLaserBeamConfig G_securityLaserBeamDefaultConfig;
extern const struct SecurityLaserEndBurstConfig G_securityLaserBeamDefaultBurstConfig;
extern const struct TimedButtonControllerSectionInfo D_L02_00249A70;
extern const struct DustyLaserConfig D_L02_00249A90;
extern const struct SectionInput D_L02_002489A0;

extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const struct DRAW_RenderContext *context, void *arg), void *arg, unsigned int priority);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(SecurityLaserBeam *beam, const struct DustyLaserConfig *dust, const struct SecurityLaserBeamConfig *config, const struct SecurityLaserEndBurstConfig *burst);
extern void Lvl01Timing03_UpdateLaserField__FP4Moby(Moby *self);
extern void Lvl01Timing03_SetCamPos__FP4Moby(Moby *self);
extern void Lvl01Timing03_DrawBursts__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *arg);
extern int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *from, Moby *to, const struct TimedButtonControllerSectionInfo *section, const struct SectionInput *inputs, unsigned char numInputs);
extern void Lvl01TimingController_DrawClankButtFire__FP4Mobyb(Moby *moby, int on);
extern int TimedButtonController_InputSequenceFinished__FP4Moby(Moby *moby);

static __inline__ const VEC4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? (const VEC4 *)g_cam_worldMat : 0;
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsActive(const Moby *controller)
{
    Bool result;

    result.value = controller->mode != 0;
    return result;
}

static __inline__ Bool IsStarted(const Moby *controller)
{
    Bool started;

    started.value = 0;
    if (controller->flags & 1) {
        started = IsActive(controller);
    }
    return started;
}

static __inline__ int IsFinished(const Moby *controller)
{
    return controller->mode == 6;
}

#define SET_FIELD_ACTIVE(state, value) \
    do { \
        unsigned int i; \
        for (i = 0; i < 4; i++) { \
            (state)->lasers[i].active = (value); \
            (state)->lasers[i].startBurstActive = (value); \
            (state)->lasers[i].endBurstActive = (value); \
        } \
    } while (0)

void Lvl01Timing03_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    Timing03Params *params = self->params;
    Timing03State *state = self->state;

    if (self->mode == 0) {
        SecurityLaserBeam *beam = state->lasers;
        SecurityLaserBeam *end = &state->lasers[4];
        const struct DustyLaserConfig *dust = &D_L02_00249A90;

        do {
            SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(beam, dust, &G_securityLaserBeamDefaultConfig, &G_securityLaserBeamDefaultBurstConfig);
            beam++;
        } while (beam < end);
        self->mode = 1;
    } else if (self->mode == 1) {
        const VEC4 *camera = GetCameraMatrix();
        const VEC4 *pos = &camera[3];
        unsigned char started;

        if (camera != 0 && pos->z < 20.0f) {
            if (!state->lasers[0].active) {
                SET_FIELD_ACTIVE(state, 1);
            }
        } else if (state->lasers[0].active) {
            SET_FIELD_ACTIVE(state, 0);
        }
        started = IsStarted(params->previousController).value;
        if (started
            && Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                params->previousController, params->controller, &D_L02_00249A70, &D_L02_002489A0, 3)) {
            state->successTime = 0.0f;
            Lvl01Timing03_SetCamPos__FP4Moby(self);
            CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(Lvl01Timing03_DrawBursts__FPC18DRAW_RenderContextPv, self, 0);
        if (TimedButtonController_InputSequenceFinished__FP4Moby(params->controller)) {
            state->successTime += 1.0f / 25.0f;
            if (state->successTime >= 10.5f) {
                Lvl01TimingController_DrawClankButtFire__FP4Mobyb(params->controller, 1);
            }
        }
        Lvl01Timing03_SetCamPos__FP4Moby(self);
        if (IsFinished(params->controller)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
    Lvl01Timing03_UpdateLaserField__FP4Moby(self);
}
