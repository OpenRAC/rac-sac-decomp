/* DanceCupidEvent_Update__FP4Mobyf -- 2024 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the cupid section of the dance: circles the camera while the button section plays,
 * then fires the arrows and either lets the dancers escape or hurts the player.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 fwd;                               /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobySub {
    char pad_00[0x10];
    float field_10;                         /* 0x10 */
} MobySub;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47;
    MobySub *sub;                           /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    struct CupidEventParams *params;        /* 0x54 */
    struct CupidEventState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct CupidEventParams {
    Moby *previous;                         /* 0x00 */
    Moby *controller;                       /* 0x04 */
    MATRIX4 *introArrow;                    /* 0x08 */
    MATRIX4 *successArrow;                  /* 0x0C */
    MATRIX4 *followArrows[2];               /* 0x10 */
    MATRIX4 *failureArrow;                  /* 0x18 */
    void *successCamera;                    /* 0x1C */
    void *followCamera;                     /* 0x20 */
    void *failureCamera;                    /* 0x24 */
    Moby *cupids[2];                        /* 0x28 */
} CupidEventParams;

typedef struct CupidEventState {
    float azimuth;                          /* 0x00 */
} CupidEventState;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x14];
    float maxHealth;                        /* 0x278 */
    char pad_27C[0xD0C];
    MATRIX4 bodyMatrix;                     /* 0xF88 */
} PLAYER;

typedef struct SectionInfo {
    int startFrame;                         /* 0x00 */
} SectionInfo;

extern PLAYER *g_pActivePlayer;
extern SectionInfo D_L07_00298D98[];
extern char D_L07_00297BB8[];
extern float D_L07_00298DB0;

extern float floorf(float x);
extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(MATRIX4 *matrix, int frame);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *previous);
extern int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *controller, const SectionInfo *info, const void *inputs, unsigned char count);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void CupidArrow_Spawn__FP7MATRIX4ffb(MATRIX4 *matrix, float speed, float delay, int intro);
extern void DanceGuest_Clap__Fv(void);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
typedef MATRIX4 *(*CameraUpdate)(float *a, float *b, int id, void *arg);

extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdate fn, void *arg);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source, int force);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos,
    float f0, float f1, int flag, float f2, float f3, float f4);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->fwd.x = in->fwd.x;
    out->fwd.y = in->fwd.y;
    out->fwd.z = in->fwd.z;
    out->fwd.w = in->fwd.w;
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

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ void SetMode(Moby *self, int mode)
{
    self->mode = mode;
    self->phase = 0;
    self->timer = 0.0f;
}

static __inline__ unsigned char IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ void Show(Moby *moby)
{
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, 1, 0);
    }
}

static __inline__ void SetCamera(void *matrix)
{
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
        CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, matrix);
}

/* Turns the player around on the spot. */
static __inline__ void TurnPlayer(const MATRIX4 *from)
{
    MATRIX4 matrix;

    CopyMatrix(&matrix, from);
    Negate((VEC3 *)&matrix.right, (VEC3 *)&matrix.right);
    Negate((VEC3 *)&matrix.fwd, (VEC3 *)&matrix.fwd);
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
}

/* Turns the countess around on the other side of the player. */
static __inline__ void TurnCountess(const MATRIX4 *from, const VEC3 *offset)
{
    MATRIX4 matrix;

    CopyMatrix(&matrix, from);
    AddScaled((VEC3 *)&matrix.pos, (VEC3 *)&matrix.pos, offset, 2.0f);
    Negate((VEC3 *)&matrix.right, (VEC3 *)&matrix.right);
    Negate((VEC3 *)&matrix.fwd, (VEC3 *)&matrix.fwd);
    Countess_SetMat__FP7MATRIX4i(&matrix, -1);
}

void DanceCupidEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    CupidEventParams *params = self->params;
    CupidEventState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();
    int result;

    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->previous)) {
            Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                controller, D_L07_00298D98, D_L07_00297BB8, 6);
            Lvl03DanceController_BeginAnimeWoosh__Fv();
            Countess_SetMat__FP7MATRIX4i(&controller->matrix, D_L07_00298D98[0].startFrame - 79);
            self->mode = 2;
            self->phase = 0;
        }
        break;

    case 2:
        if (self->phase == 0) {
            state->azimuth += -0.025f;
            state->azimuth = WrapAngle(state->azimuth);
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(state->azimuth, 10000, 1.0f, 3);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.0f, 10000, 1.0f, 3);
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, 10000, 1.0f, 3);
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 10000, 1.0f, 3);
            CAMDRIVER_EnableControl__Fb(0);
            CAMDRIVER_SetCollision__FbN20(0, 0, 0);
            if (IsInMode(controller, 5)) {
                CupidArrow_Spawn__FP7MATRIX4ffb(params->introArrow, 5.0f * (1.0f / 25.0f), 0.0f, 1);
                SetCamera(&self->matrix);
                Lvl03DanceController_StopAnimeWoosh__Fv();
                player->moby->sub->field_10 = 0.0f;
                countess->sub->field_10 = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 2.5f) {
                result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
                if (result == 0) {
                    VEC3 offset;

                    Show(params->cupids[0]);
                    Show(params->cupids[1]);
                    Sub(&offset, (VEC3 *)&player->matrix.pos, (VEC3 *)&countess->matrix.pos);
                    TurnPlayer(&player->matrix);
                    CopyMatrix(&player->bodyMatrix, &player->moby->matrix);
                    TurnCountess(&countess->matrix, &offset);
                    SetCamera(params->successCamera);
                    CupidArrow_Spawn__FP7MATRIX4ffb(params->successArrow, 5.0f * (1.0f / 25.0f), 0.0f, 0);
                    CupidArrow_Spawn__FP7MATRIX4ffb(params->successArrow, 5.0f * (1.0f / 25.0f), 0.1f, 0);
                    SetMode(self, 3);
                    DanceGuest_Clap__Fv();
                } else if (result == 1) {
                    player->matrix.pos.x = player->moby->matrix.pos.x += -5.0f;
                    countess->matrix.pos.x += -5.0f;
                    CupidArrow_Spawn__FP7MATRIX4ffb(params->failureArrow, 7.5f * (1.0f / 25.0f), 0.0f, 0);
                    SetCamera(params->failureCamera);
                    SetMode(self, 4);
                }
                player->moby->sub->field_10 = 1.0f;
                countess->sub->field_10 = 1.0f;
                self->phase = 0;
            }
        }
        break;

    case 3:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 3.0f) {
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xA76A98BE, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                CupidArrow_Spawn__FP7MATRIX4ffb(params->followArrows[0], 0.0f, 0.0f, 0);
                CupidArrow_Spawn__FP7MATRIX4ffb(params->followArrows[1], 0.0f, 0.0f, 0);
                SetCamera(params->followCamera);
                self->phase = 1;
                self->timer = 0.0f;
            }
        } else if (self->phase == 1) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 3.0f) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;

    case 4:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.5f) {
                DanceGuest_Clap__Fv();
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(player->maxHealth * D_L07_00298DB0,
                    0, 1, &self->matrix.pos, 0, self, 0);
                self->phase = 1;
            }
        } else {
            if (IsInMode(controller, 6)) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;
    }
}
