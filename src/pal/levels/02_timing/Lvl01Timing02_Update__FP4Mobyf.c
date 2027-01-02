/* Lvl01Timing02_Update__FP4Mobyf -- 572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the laser beams, keeps them lit only while the camera is in their part
 * of the room, and runs the button sequence until the moby can be destroyed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

/* One beam of the field. */
typedef struct SecurityLaserBeam {
    char pad_00[0x5C];
    unsigned char active;           /* 0x5C */
    char pad_5D[0x5F];
    unsigned char startBurstActive; /* 0xBC */
    char pad_BD[3];
    VEC3 start;                     /* 0xC0 */
    VEC3 end;                       /* 0xCC */
    char pad_D8[0x18];
    unsigned char endBurstActive;   /* 0xF0 */
    char pad_F1[0x23];
} SecurityLaserBeam;

/* A position on the floor. */
typedef struct FloorPoint {
    float x, z;
} FloorPoint;

typedef struct LaserFieldState {
    SecurityLaserBeam lasers[8];    /* 0x000 */
    FloorPoint targets[8];          /* 0x8A0 */
    FloorPoint origins[8];          /* 0x8E0 */
    float successTime;              /* 0x920 */
} LaserFieldState;

typedef struct CurveData {
    int count;                      /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} CurveData;

typedef struct LaserFieldLinks {
    struct Moby *controller;        /* 0x00 */
    struct Moby *buttons;           /* 0x04 */
    CurveData *startCurve;          /* 0x08 */
    CurveData *endCurve;            /* 0x0C */
} LaserFieldLinks;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LaserFieldLinks *links;         /* 0x54 */
    LaserFieldState *state;         /* 0x58 */
    char pad_5C[0x14];
    float moveTime;                 /* 0x70 */
} Moby;

struct DustyLaserConfig;
struct SecurityLaserBeamConfig;
struct SecurityLaserEndBurstConfig;
struct TimedButtonControllerSectionInfo;
struct SectionInput;

extern const struct DustyLaserConfig D_L02_00249A28;
extern const struct SecurityLaserBeamConfig G_securityLaserBeamDefaultConfig;
extern const struct SecurityLaserEndBurstConfig G_securityLaserBeamDefaultBurstConfig;
extern const struct TimedButtonControllerSectionInfo D_L02_00249A08;
extern const struct SectionInput D_L02_00248990;
extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];

extern void SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(SecurityLaserBeam *beam, const struct DustyLaserConfig *dust, const struct SecurityLaserBeamConfig *config, const struct SecurityLaserEndBurstConfig *burst);
extern int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, Moby *buttons, const struct TimedButtonControllerSectionInfo *info, const struct SectionInput *input, unsigned char count);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern int TimedButtonController_InputSequenceFinished__FP4Moby(Moby *moby);
extern void Lvl01TimingController_DrawClankButtFire__FP4Mobyb(Moby *moby, int on);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void Lvl01Timing02_UpdateLaserField__FP4Moby(Moby *self);

static __inline__ const VEC4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? (const VEC4 *)g_cam_worldMat : 0;
}

static __inline__ int IsFinished(const Moby *buttons)
{
    return buttons->mode == 6;
}

#define SET_FIELD_ACTIVE(state, value) \
    do { \
        SecurityLaserBeam *beam = (state)->lasers; \
        do { \
            beam->active = (value); \
            beam->startBurstActive = (value); \
            beam->endBurstActive = (value); \
            beam++; \
        } while (beam < &(state)->lasers[8]); \
    } while (0)

void Lvl01Timing02_Update__FP4Mobyf(Moby *self, float dt)
{
    LaserFieldState *state = self->state;
    LaserFieldLinks *links = self->links;

    if (self->mode == 0) {
        SecurityLaserBeam *beam = state->lasers;
        const struct DustyLaserConfig *dust = &D_L02_00249A28;

        do {
            SecurityLaserBeam_Start__FP17SecurityLaserBeamPC16DustyLaserConfigPC23SecurityLaserBeamConfigPC27SecurityLaserEndBurstConfig(beam, dust, &G_securityLaserBeamDefaultConfig, &G_securityLaserBeamDefaultBurstConfig);
            beam++;
        } while (beam < &state->lasers[8]);
        self->mode = 1;
    } else if (self->mode == 1) {
        const VEC4 *camera = GetCameraMatrix();
        const VEC4 *pos = &camera[3];

        if (camera != 0 && (pos->x > 25.0f || pos->z < 25.0f)) {
            if (!state->lasers[0].active) {
                SET_FIELD_ACTIVE(state, 1);
            }
        } else if (state->lasers[0].active) {
            SET_FIELD_ACTIVE(state, 0);
        }
        if (Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(links->controller, links->buttons, &D_L02_00249A08, &D_L02_00248990, 1)) {
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        if (TimedButtonController_DidPlayerSucceed__FP4Moby(links->buttons) == 1 && TimedButtonController_InputSequenceFinished__FP4Moby(links->buttons)) {
            state->successTime += 1.0f / 25.0f;
            if (state->successTime >= 3.46f) {
                Lvl01TimingController_DrawClankButtFire__FP4Mobyb(links->buttons, 1);
            }
        }
        if (IsFinished(links->buttons)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }
    Lvl01Timing02_UpdateLaserField__FP4Moby(self);
}
