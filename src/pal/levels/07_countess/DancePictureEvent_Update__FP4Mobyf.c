/* DancePictureEvent_Update__FP4Mobyf -- 948 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the painting event of the dance: starts the button sequence, orbits
 * the camera while it is played, then places the dancers for the result, lets
 * the guests clap and activates the painting.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                         /* 0x00 */
    VEC4 up;                            /* 0x10 */
    VEC4 fwd;                           /* 0x20 */
    VEC4 pos;                           /* 0x30 */
} MATRIX4;

typedef struct PLAYER {
    MATRIX4 matrix;                     /* 0x00 */
} PLAYER;

typedef struct PictureLinks {
    struct Moby *trigger;               /* 0x00 */
    struct Moby *controller;            /* 0x04 */
    MATRIX4 *failMatrix;                /* 0x08 */
    MATRIX4 *successMatrix;             /* 0x0C */
    struct Moby *painting;              /* 0x10 */
} PictureLinks;

typedef struct PictureState {
    float azimuth;                      /* 0x00 */
} PictureState;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;                 /* 0x45 */
    unsigned char phase;                /* 0x46 */
    char pad_47[0xD];
    PictureLinks *params;               /* 0x54 */
    PictureState *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                        /* 0x70 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern float g_l3dc_dance_offset;
extern char D_L07_00298F98[];
extern char D_L07_00297BA0[];
extern float D_L07_00298FB0;

extern float floorf(float x);
extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(MATRIX4 *matrix, int anim);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const void *info, const void *input, unsigned char count);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void Lvl03Painting_Activate__FP4Mobyf(Moby *painting, float delay);
extern void DanceGuest_Clap__Fv(void);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void DancePictureEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    PictureLinks *links = self->params;
    PictureState *state = self->state;
    Moby *controller = links->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();

    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, links->trigger)
            && Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L07_00298F98, D_L07_00297BA0, 3)) {
            Lvl03DanceController_BeginAnimeWoosh__Fv();
            Countess_SetMat__FP7MATRIX4i(&controller->matrix, -1);
            self->mode = 2;
            self->timer = 0.0f;
            self->phase = 0;
        }
        break;
    case 2:
        state->azimuth += -0.025f;
        state->azimuth = WrapAngle(state->azimuth);
        CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(state->azimuth, 10000, 1.0f, 3);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.0f, 10000, 1.0f, 3);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, 10000, 1.0f, 3);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 10000, 1.0f, 3);
        CAMDRIVER_EnableControl__Fb(0);
        CAMDRIVER_SetCollision__FbN20(0, 0, 0);
        if (IsInMode(controller, 5)) {
            MATRIX4 *matrix = 0;
            int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);

            if (result == 0) {
                matrix = links->failMatrix;
                self->mode = 3;
                self->timer = 0.0f;
                self->phase = 0;
            } else if (result == 1) {
                matrix = links->successMatrix;
                self->mode = 4;
                self->timer = 0.0f;
                self->phase = 0;
            }
            Countess_SetMat__FP7MATRIX4i(matrix, -1);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, matrix);
            AddScaled(&countess->matrix.pos, &countess->matrix.pos, &player->matrix.fwd, g_l3dc_dance_offset);
            Lvl03DanceController_StopAnimeWoosh__Fv();
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
        }
        break;
    case 3:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 0.5f) {
                DanceGuest_Clap__Fv();
                Lvl03Painting_Activate__FP4Mobyf(links->painting, 0.0f);
                self->phase = 1;
            }
        }
        if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    case 4:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 2.25f) {
                DanceGuest_Clap__Fv();
                Lvl03Painting_Activate__FP4Mobyf(links->painting, D_L07_00298FB0);
                self->phase = 1;
            }
        }
        if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
