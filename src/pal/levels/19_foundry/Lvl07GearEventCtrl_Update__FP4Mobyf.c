/* Lvl07GearEventCtrl_Update__FP4Mobyf -- 2292 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the gear event step by step: waits for a cufflink bomb to enter the trigger, then follows it along its
 * track with the camera, kills the midges when it arrives, moves the first midge on in the same direction until
 * it enters a trigger of its own, makes the light flicker with sparks until it stays green, raises the gears, and
 * at last gives the camera back, opens the door of the event and removes the controller. The colour of the light
 * is given to its render object on every step of the flicker.
 *
 * Reconstructed form: the search for the bomb is an inline function of its own here, with the phase it looks for as a
 * parameter that is converted to a byte for the comparison. The retail code has no instruction for that conversion. Both
 * show in the register that the phase has for itself, although it is the same number 1 that is written to the listener
 * flag and to the mode, and which is set behind the register for those two. Without the parameter the compiler keeps
 * one register for all three; without the conversion it sets the one for the phase first.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Color {
    unsigned char c[4];
} Color;

typedef struct ApeObj {
    char pad_00[0x130];
    Color color;                    /* 0x130 */
} ApeObj;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[6];
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64: the low four bits are the phase */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

/* A matrix row seen as a vector of three. */
#define ROW(moby, index) ((VEC3 *)&(moby)->matrix.row[index])

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct STREAK_Config STREAK_Config;
typedef struct Trigger Trigger;
typedef struct BlendToCameraContext BlendToCameraContext;

typedef struct STREAK_ConeEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0;                  /* 0x0C */
    float radius1;                  /* 0x10 */
    VEC3 axis;                      /* 0x14 */
    float minCosine;                /* 0x20 */
    const STREAK_Config *config;    /* 0x24 */
} STREAK_ConeEmitter;

typedef struct TrackParams {
    void *path;                     /* 0x00 */
    float speed;                    /* 0x04 */
} TrackParams;

typedef struct GearEventState {
    Moby *bomb;                     /* 0x00: the cufflink bomb that is followed */
    VEC3 direction;                 /* 0x04 */
    float flicker;                  /* 0x10 */
    Moby *camera;                   /* 0x14 */
    int unk_18;                     /* 0x18 */
    float fov;                      /* 0x1C */
} GearEventState;

typedef struct GearEventParams {
    Moby *midge;                    /* 0x00 */
    Moby *midges[2];                /* 0x04 */
    Trigger *startTrigger;          /* 0x0C */
    Moby *arrivalCamera;            /* 0x10 */
    Moby *track;                    /* 0x14 */
    Moby *light;                    /* 0x18 */
    Moby *followCamera;             /* 0x1C */
    Moby *gears[3];                 /* 0x20 */
    Moby *gearCamera;               /* 0x2C */
    Trigger *arrivalTrigger;        /* 0x30 */
    Trigger *midgeEndTrigger;       /* 0x34 */
    Trigger *midgeTrigger;          /* 0x38 */
    Trigger *delayTrigger;          /* 0x3C */
    Moby *mobys_40[3];              /* 0x40 */
} GearEventParams;

typedef struct MobyPtr {
    Moby *moby;                     /* 0x00 */
} MobyPtr;

typedef MATRIX4 *CameraUpdate(float *a, float *b, int id, void *context);

extern MobyPtr D_L19_00278778;
extern MobyPtr D_L19_0027877C;
extern int D_L19_00278780;
extern const VEC3 D_L19_002BB6A8[];
extern STREAK_Config D_L19_002BB6E8;
extern BlendToCameraContext D_L19_003BF080;
extern SOUND_ASSET_HANDLE D_L19_003BF0F0[];
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern int rand(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void CuffLinkBomb_ForceDelayed__FP4Moby(Moby *moby);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdate *update, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, CameraUpdate *update, void *arg, const MATRIX4 *from, float step, BlendToCameraContext *context);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *context);
extern MATRIX4 *CAMERA_ReturnMatrixWithFovUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *context);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void MOBY_SetEnemyCanUpdate__Fb(unsigned char enable);
extern void Lvl07GearEventMidge_DieMidgeDie__FP4MobybT1(Moby *moby, int second, int skip);
extern void Lvl07Gear_Rise__FP4Mobyb(Moby *moby, int immediate);
extern int Lvl07Gear_IsTangled__FP4Moby(Moby *moby);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int count, float age, float step);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

extern unsigned int MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, const VEC3 *offset, float volume, float pitch, int a, float b, int c);

extern void GLOBALVARS_SetDoorOpen__FUi(unsigned int door);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int giveXp, int spawnBolts, int countDeath);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void VEC_ScaleAdd(VEC3 *out, const VEC3 *a, const VEC3 *v, float scale)
{
    out->x = a->x + v->x * scale;
    out->y = a->y + v->y * scale;
    out->z = a->z + v->z * scale;
}

static __inline__ float RandomFloat(float low, float high)
{
    return rand() * 4.656613e-10f * high + low;
}

static __inline__ void Raise(Moby *moby, float height)
{
    moby->matrix.row[3].y += height;
}

/* Makes the sound listener follow a matrix instead of the camera, or gives it back to the camera. */
static __inline__ void SetListener(unsigned char enable, const MATRIX4 *m)
{
    g_update_listener_override = enable;
    if (enable)
        g_update_listener_overrideMat = *m;
}

static __inline__ void Unpack(Color *out, unsigned int packed)
{
    out->c[0] = packed;
    out->c[1] = packed >> 8;
    out->c[2] = packed >> 16;
    out->c[3] = packed >> 24;
}

static __inline__ void SetObjectColor(Moby *moby, const Color *in)
{
    Color color = *in;

    moby->object->color = color;
}

static __inline__ void UpdateLightColor(Moby *light)
{
    if (light->object != 0) {
        Color color;

        Unpack(&color, light->color);
        SetObjectColor(light, &color);
    }
}

static __inline__ unsigned char IsGreen(const Moby *light)
{
    return light->mode == 1;
}

static __inline__ void SetGreen(Moby *light)
{
    light->mode = 1;
    light->color = 0xFF00FF00;
}

static __inline__ void SetRed(Moby *light)
{
    light->mode = 0;
    light->color = 0xFF0000FF;
}

/* Throws sparks at one of the five spots of the light. */
static __inline__ void EmitSparks(Moby *self, Moby *light)
{
    STREAK_ConeEmitter emitter;
    const VEC3 *offset = &D_L19_002BB6A8[rand() % 5];

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&emitter.center, &light->matrix, offset);
    VEC_Copy(&emitter.axis, ROW(self, 2));
    emitter.radius0 = 0.01f;
    emitter.radius1 = 0.01f;
    emitter.minCosine = 0.0f;
    emitter.config = &D_L19_002BB6E8;
    EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L19_00278780, &emitter, 4, 0.0f, 0.0f);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(1, &emitter.center);
    MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(self, D_L19_003BF0F0, offset, 1.0f, 1.0f, 1, 1.0f, 0);
}

/* Whether a moby is inside a trigger. */
static __inline__ int IsInside(const Trigger *trigger, const Moby *moby)
{
    return TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, ROW(moby, 3));
}

/* Waits for a bomb in this phase to come into the start trigger, and then starts the event with it. A bomb in
   the delay trigger must wait before it explodes. */
static __inline__ void WaitForBomb(Moby *self, GearEventParams *params, GearEventState *state, int phase)
{
    Moby *bomb;

    for (bomb = D_L19_00278778.moby; bomb != D_L19_0027877C.moby; bomb++) {
        if ((bomb->flags & 0xF) == (unsigned char)phase) {
            if (IsInside(params->delayTrigger, bomb))
                CuffLinkBomb_ForceDelayed__FP4Moby(bomb);
            if (IsInside(params->startTrigger, bomb)) {
                unsigned int i;

                state->bomb = bomb;
                VEC_ScaleAdd(ROW(params->followCamera, 3), ROW(bomb, 3), &state->direction, -2.0f);
                Raise(params->followCamera, 0.75f);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                    CAMERA_ReturnMatrixWithFovUpdateCallback__FPfT014CameraSystemIDPv, &state->camera);
                SetListener(1, &params->followCamera->matrix);
                CONTROLLER_SetActiveContext__FUi(0x1000);
                MOBY_SetEnemyCanUpdate__Fb(0);
                for (i = 0; i < 3; i++)
                    params->mobys_40[i]->mode = 2;
                self->mode = 1;
                return;
            }
        }
    }
}

void Lvl07GearEventCtrl_Update__FP4Mobyf(Moby *self, float dt)
{
    GearEventParams *params = self->params;
    GearEventState *state = self->state;

    switch (self->mode) {
    case 0:
        WaitForBomb(self, params, state, 1);
        break;
    case 1: {
        TrackParams *track;

        state->bomb->timer = 30.0f;
        track = params->track->params;
        VEC_AddScaled(ROW(state->bomb, 3), &state->direction, track->speed);
        VEC_AddScaled(ROW(params->followCamera, 3), &state->direction, track->speed);
        if (IsInside(params->arrivalTrigger, state->bomb)) {
            const MATRIX4 *from = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;

            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0,
                CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->arrivalCamera, from, -1.0f / (0.5f * 25.0f), &D_L19_003BF080);
            self->mode = 2;
        }
        break;
    }
    case 2:
        state->bomb->timer = 1e30f;
        VEC_AddScaled(ROW(state->bomb, 3), &state->direction, ((TrackParams *)params->track->params)->speed);
        if (IsInside(params->midgeTrigger, state->bomb)) {
            unsigned int i;

            Lvl07GearEventMidge_DieMidgeDie__FP4MobybT1(params->midge, 1, 0);
            for (i = 0; i < 2; i++)
                Lvl07GearEventMidge_DieMidgeDie__FP4MobybT1(params->midges[i], 0, 0);
            self->timer = 0.0f;
            state->bomb->timer = 0.0f;
            self->mode = 3;
        }
        break;
    case 3:
        if (!IsInside(params->midgeEndTrigger, params->midge)) {
            VEC_AddScaled(ROW(params->midge, 3), &state->direction, 1.6f * (1.0f / 25.0f));
        } else {
            self->timer = 0.0f;
            self->mode = 4;
        }
        break;
    case 4: {
        Moby *light;

        self->timer += 1.0f / 25.0f;
        state->flicker -= 1.0f / 25.0f;
        light = params->light;
        if (self->timer <= 2.5f) {
            if (state->flicker <= 0.0f) {
                state->flicker = RandomFloat(0.01f, 0.19f);
                if (IsGreen(light))
                    SetRed(light);
                else
                    SetGreen(light);
                EmitSparks(self, light);
            }
        } else if (!IsGreen(light)) {
            SetGreen(light);
        }
        if (self->timer > 4.0f) {
            self->timer = 0.0f;
            self->mode = 6;
        }
        UpdateLightColor(light);
        break;
    }
    case 6: {
        const MATRIX4 *from;
        unsigned int i;

        for (i = 0; i < 3; i++)
            Lvl07Gear_Rise__FP4Mobyb(params->gears[i], 0);
        from = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0,
            CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->gearCamera, from, -1.0f / (0.5f * 25.0f), &D_L19_003BF080);
        SetListener(1, &params->gears[0]->matrix);
        self->timer = 0.0f;
        self->mode = 7;
        break;
    }
    case 7:
        self->timer += dt;
        if (self->timer > 3.3f) {
            unsigned int i;

            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0,
                CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, &params->gearCamera->matrix, -1.0f / (0.5f * 25.0f), &D_L19_003BF080);
            CONTROLLER_SetActiveContext__FUi(2);
            SetListener(0, 0);
            MOBY_SetEnemyCanUpdate__Fb(1);
            for (i = 0; i < 3; i++) {
                if (!Lvl07Gear_IsTangled__FP4Moby(params->mobys_40[i]))
                    params->mobys_40[i]->mode = 0;
            }
            GLOBALVARS_SetDoorOpen__FUi(self->door);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    case 8:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
}
