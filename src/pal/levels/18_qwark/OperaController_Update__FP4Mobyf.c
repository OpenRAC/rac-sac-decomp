/* OperaController_Update__FP4Mobyf -- 4120 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the opera of the level: sets the camera and hides the counters, then raises the screen, plays the
 * verse, lowers the screen and starts the next verse, and shows the film before the first verse and
 * after the last one. The player is kept inside the stage.
 * As in the retail code, the fourth components of the matrix rows and of the scale copied to the
 * render object of the screen are never set.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    int lightMask;                  /* 0x118 */
    char pad_11C[0x14];
    Color tint;                     /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ AVec3 *Row(const AMtx *self, int i)
{
    return (AVec3 *)&self->row[i];
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void SetFrom(AVec3 *out, const VEC4 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix(AMtx *out, const MATRIX4 *in)
{
    SetFrom(Row(out, 0), &in->row[0]);
    SetFrom(Row(out, 1), &in->row[1]);
    SetFrom(Row(out, 2), &in->row[2]);
    SetFrom(Row(out, 3), &in->row[3]);
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const AVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const AMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

/* Splits the length of the axes from the matrix: the object keeps the two apart. */
static __inline__ void PlaceObject(ApeObj *self, const MATRIX4 *world)
{
    AVec3 scale;
    AMtx matrix;
    AMtx copy;
    int scaled = 0;

    SetMatrix(&copy, world);
    CopyMatrix(&matrix, &copy);
    scale.v.x = Dot(Row(&matrix, 0), Row(&matrix, 0));
    scale.v.y = Dot(Row(&matrix, 1), Row(&matrix, 1));
    scale.v.z = Dot(Row(&matrix, 2), Row(&matrix, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Unit(Row(&matrix, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Unit(Row(&matrix, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Unit(Row(&matrix, 2));
    }
    if (scaled) {
        SetScale(self, &scale);
    } else if (self->def->kind == 0x6B11F90E) {
        SetScale(self, &_10AVec3Const$ONE);
    }
    SetObjectMatrix(self, &matrix);
}

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char step;             /* 0x46 */
    char pad_47[5];
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    struct ControllerParams *params;    /* 0x54 */
    struct ControllerState *state;  /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct ControllerParams {
    Moby *screen;                   /* 0x00 */
    Moby *camera;                   /* 0x04 */
} ControllerParams;

typedef struct BlendToCameraContext { char data[0x6C]; } BlendToCameraContext;

typedef struct ControllerState {
    float inverseLength[3];         /* 0x00 */
    unsigned int musicStep;         /* 0x0C */
    float musicPause;               /* 0x10 */
    int unk_14;                     /* 0x14 */
    BlendToCameraContext blend;     /* 0x18 */
    float effectsVolume;            /* 0x84 */
    unsigned char blendCamera;      /* 0x88 */
} ControllerState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x224];
    Moby *moby;                     /* 0x260 */
    char pad_264[0xE8];
    int unk_34C;                    /* 0x34C */
} PLAYER;

/* What belongs to one verse of the opera. */
typedef struct VerseInfo {
    int group;                      /* 0x00 */
    const char *introMusic;         /* 0x04 */
    const char *loopMusic;          /* 0x08 */
    void (*begin)(void);            /* 0x0C */
    int (*isDone)(void);            /* 0x10 */
    void (*end)(void);              /* 0x14 */
    unsigned int flags;             /* 0x18 */
    float quietVolume;              /* 0x1C */
} VerseInfo;

typedef struct SoundStreamInstance {
    char pad_00[8];
    float volume;                   /* 0x08 */
} SoundStreamInstance;

typedef MATRIX4 *(*CameraUpdateFn)(float *a, float *b, int camera, void *data);
extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern const VEC3 g_zeroVec3;
extern const VerseInfo D_L18_0024CBE8[];
extern int D_L18_00214204;
extern SoundStreamInstance *D_L18_00214208;
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_Reset__Fv(void);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int camera, void *data);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int camera, void *data);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int camera, CameraUpdateFn update, void *data);

extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int camera, CameraUpdateFn update, void *data, const MATRIX4 *from, float duration, BlendToCameraContext *context);

extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void HUD_HideAmmoCounter__FUi(unsigned int frames);
extern void HUD_HideBoltCounter__FUi(unsigned int frames);
extern void SNDSTREAM_SetMaxMusicVolume__Ff(float volume);
extern float SNDSTREAM_GetGlobalVolume__F11STREAM_TYPE(int type);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int frames);
extern void GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(float volume);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern int OperaController_BeginVerse__FUi(unsigned int verse);
extern int OperaController_EndVerse__Fv(void);
extern void OperaController_IntroMovieFinishedCB__FPv(void *context);
extern void OperaController_OutroMovieFinishedCB__FPv(void *context);
extern void OperaController_UpdateMusic__FP4Moby(Moby *moby);
extern void OperaController_UpdateGeomGroups__FP4Moby(Moby *moby);
extern void OperaController_BoundPointTight__FP4VEC3(VEC3 *point);

static __inline__ Bool NearlyZero(float a)
{
    Bool result;

    result.value = __builtin_fabsf(a) <= 0.00001f;
    return result;
}

static __inline__ Bool NearlyEqual(float a, float b)
{
    Bool result;

    result.value = __builtin_fabsf(a - b) <= 0.00001f;
    return result;
}

static __inline__ float SmoothStep(const float *from, const float *to, float t)
{
    float square;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    square = t * t;
    return (*to - *from) * (-2.0f * square * t + 3.0f * square) + *from;
}

static __inline__ void AdvanceTimer(float *timer, float step)
{
    *timer += step;
    if (*timer > 1.0f) {
        *timer = 1.0f;
    }
}

/* Advances the timer and eases the value; true once the timer is full. */
static __inline__ unsigned char EaseTo(float *value, float from, float to, float *timer, float step)
{
    AdvanceTimer(timer, step);
    *value = SmoothStep(&from, &to, *timer);
    if (NearlyEqual(*timer, 1.0f).value) {
        return 1;
    }
    return 0;
}

static __inline__ int GetWorldIndex(void)
{
    if (G_levelId != 0) {
        return (G_levelId - 1) / 3 + 1;
    }
    return 0;
}

static __inline__ unsigned int IsLevelFlagSet(unsigned char bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((GetWorldIndex() - 1) * 2, bit);
}

static __inline__ void PlaceScreen(Moby *screen)
{
    if (screen->object != 0) {
        PlaceObject(screen->object, &screen->mat);
    }
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void OperaController_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;

    g_pActivePlayer->unk_34C = 0x13;
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(12.0f, 10, 0.25f, 0);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(2.0f, 10, 0.25f, 0);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.25f, 10, 0.25f, 0);
    HUD_HideAmmoCounter__FUi(3);
    HUD_HideBoltCounter__FUi(3);
    SNDSTREAM_SetMaxMusicVolume__Ff(1.0f);
    SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
    if (self->mode == 2) {
        if (self->step == 0) {
            Moby *screen = params->screen;

            if (EaseTo(&screen->mat.row[3].y, 0.0f, LEVEL_GetBackupMobyMatrix__FPC4Moby(screen)->row[3].y, &self->timer, 1.0f / 50.0f)) {
                CONTROLLER_SetActiveContext__FUi(2);
                if (state->blendCamera) {
                    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                        0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, &params->camera->mat, -1.0f / 50.0f, &state->blend);
                    state->blendCamera = 0;
                } else {
                    g_pActivePlayer->moby->flags &= ~0x20;
                    CAMDRIVER_Reset__Fv();
                    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                }
                self->mode = 3;
            }
            PlaceScreen(screen);
        }
    } else if (self->mode == 4) {
        if (self->step == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.5f) {
                CONTROLLER_SetActiveContext__FUi(0);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
                g_pActivePlayer->moby->flags |= 0x20;
                self->step = 1;
                self->timer = 0.0f;
            }
        } else if (self->step == 1) {
            Moby *screen = params->screen;

            if (EaseTo(&screen->mat.row[3].y, LEVEL_GetBackupMobyMatrix__FPC4Moby(screen)->row[3].y, 0.0f, &self->timer, 1.0f / 50.0f)) {
                if (D_L18_0024CBE8[D_L18_00214204].end != 0) {
                    D_L18_0024CBE8[D_L18_00214204].end();
                }
                PLAYER_SetPosition__FPC4VEC3(&g_zeroVec3);
                self->timer = 0.0f;
                self->step = 2;
            }
            PlaceScreen(screen);
        }
        if (state->musicStep == 0) {
            self->mode = 5;
        }
    } else if (self->mode == 5) {
        if (D_L18_00214204 + 1 >= 5) {
            if (!IsLevelFlagSet(5)) {
                self->flags |= 0x10;
                VID_MovieRequest__FUibPFPv_vPviT1(5, 1, OperaController_OutroMovieFinishedCB__FPv, self, 0, 1);
            } else {
                OperaController_OutroMovieFinishedCB__FPv(self);
            }
            return;
        }
        OperaController_BeginVerse__FUi(D_L18_00214204 + 1);
    } else if (self->mode == 3) {
        float volume = D_L18_00214208->volume;

        if (NearlyZero(SNDSTREAM_GetGlobalVolume__F11STREAM_TYPE(0)).value || D_L18_0024CBE8[D_L18_00214204].quietVolume <= volume) {
            state->effectsVolume += 1.0f / (0.75f * 25.0f);
            if (state->effectsVolume > 1.0f) {
                state->effectsVolume = 1.0f;
            }
            GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(state->effectsVolume);
        } else {
            state->effectsVolume -= 1.0f / (0.75f * 25.0f);
            if (state->effectsVolume < 0.33f) {
                state->effectsVolume = 0.33f;
            }
            GLOBALVARS_TemporarilyOverrideGlobalEffectsVolumeDirect__Ff(state->effectsVolume);
        }
        if (D_L18_0024CBE8[D_L18_00214204].isDone != 0 && D_L18_0024CBE8[D_L18_00214204].isDone()) {
            OperaController_EndVerse__Fv();
        }
    } else if (self->mode == 1) {
        /* Nothing to do: the retail code tests for this mode too. */
    } else if (self->mode == 0) {
        if (self->step == 0) {
            int verse = D_L18_00214204;

            if (verse < 0) {
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
                self->step = 1;
            } else {
                D_L18_00214204 = -1;
                OperaController_BeginVerse__FUi(verse);
            }
        } else if (self->step == 1) {
            OperaController_BeginVerse__FUi(0);
        }
    } else if (self->mode == 6) {
        if (self->step == 0) {
            if (!IsLevelFlagSet(4)) {
                VID_MovieRequest__FUibPFPv_vPviT1(4, 0, OperaController_IntroMovieFinishedCB__FPv, self, 0, 1);
            } else {
                OperaController_IntroMovieFinishedCB__FPv(self);
            }
        }
    }
    OperaController_UpdateMusic__FP4Moby(self);
    OperaController_UpdateGeomGroups__FP4Moby(self);
    {
        VEC3 place;

        CopyVec3(&place, &g_pActivePlayer->pos);
        OperaController_BoundPointTight__FP4VEC3(&place);
        PLAYER_SetPosition__FPC4VEC3(&place);
    }
}
