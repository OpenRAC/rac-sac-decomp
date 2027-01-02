/* GCS_Update__FP4Mobyf -- 884 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of the giant Clank stage: fades the screen and the sound in,
 * registers the draw callbacks and updates every subsystem in turn.
 * The values that the draw callback registrations return are not used.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCS_State {
    char pad_00000[0x4403C];
    unsigned char firstUpdate;              /* 0x4403C */
    char pad_4403D[0xF];
    float fadeTime;                         /* 0x4404C, in frames */
    char pad_44050[0x20];
    float speed;                            /* 0x44070 */
} GCS_State;

typedef struct GCS_World {
    char pad_00[0x60];
    VEC3 forward;                           /* 0x60 */
    char pad_6C[0x30];
    VEC3 velocity;                          /* 0x9C */
} GCS_World;

extern GCS_State g_gcs;
extern unsigned char g_update_shadows;
extern unsigned char g_looping;
extern int D_L24_003A2EB8;
extern VEC3 D_L24_003A2ED8;
extern GCS_World D_L24_003A3060;

extern float sqrtf(float x);
extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void FADEOVERLAY_SetColor__FUiUcUc(unsigned int color, unsigned char layer, unsigned char mode);
extern void GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(float volume);
extern void MOBY_RegisterPostUpdateCallback__FP4MobyPFP4Moby_v(Moby *moby, void (*callback)(Moby *));
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *), int stage);
extern int MOBY_RegisterDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *), int stage);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int, void *), void *arg);
extern void GCS_PostUpdateCallback__FP4Moby(Moby *moby);
extern void GCS_PreDrawCallback__FP4Moby(Moby *moby);
extern void GCS_DrawBeforeMobysCallback__F10DRAW_LayerPv(int layer, void *arg);
extern void GCS_DrawBeforeMobysCallback__FP4Moby(Moby *moby);
extern void GCS_DrawAfterMobysCallback__FP4Moby(Moby *moby);
extern void GCSHDR_Render__F10DRAW_LayerPv(int layer, void *arg);
extern void GCS_FirstUpdate__Fv(void);
extern void GCS_DebugPreUpdate__Fv(void);
extern void GCS_LevelUpdate__Fv(void);
extern void LWANIM_PreUpdate__Fv(void);
extern void GCSWORLD_PreUpdate__Fv(void);
extern void GCS_RailUpdate__Fv(void);
extern void GCSWORLD_Clear__Fv(void);
extern void GCSWORLD_UpdateEnvironment__Fv(void);
extern void GCSPAR_StreckSetDragMotion__FRC4VEC3(const VEC3 *motion);
extern void GCS_EntitySpawnerUpdate__Fv(void);
extern void GCS_SpeckEmitterUpdate__Fv(void);
extern void GCSASTEROID_Update__Fv(void);
extern void GCSHIP_Update__Fv(void);
extern int GCSMEGAROCK_GetActiveCount__Fv(void);
extern void GCS_EntityReset__Fv(void);
extern void GCS_QueueCompleteLevel__Fv(void);
extern void GCSPAR_Update__Fv(void);
extern void GCSPICKUP_Update__Fv(void);
extern void GCS_HudUpdate__Fv(void);
extern void GCSSOUND_Update__Fv(void);
extern void CAMSHAKE_SetDistanceScale__Ff(float scale);
extern void GCS_GameStateUpdate__Fv(void);

/* The screen stays black, then it fades in; both times are in frames, 25 a second. */
#define BLACK_TIME (1.0f / 3.0f * 25.0f)
#define FADE_TIME (1.0f / 6.0f * 25.0f)

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ int IsOtherState(int state)
{
    return D_L24_003A2EB8 != state;
}

void GCS_Update__FP4Mobyf(Moby *self, float dt)
{
    VEC3 drag;
    float time;
    float fade;
    float speed;

    PROFILER_BeginBlock__FPCcUi("GCS_Update", 0);
    g_update_shadows = 0;
    if (g_gcs.firstUpdate) {
        GCS_FirstUpdate__Fv();
        g_gcs.firstUpdate = 0;
    }
    GCS_DebugPreUpdate__Fv();

    time = g_gcs.fadeTime + 1.0f;
    if (time < BLACK_TIME) {
        FADEOVERLAY_SetColor__FUiUcUc(0xFF000000, 0x20, 2);
        GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(0.0f);
        g_gcs.fadeTime = time;
    } else if (time < BLACK_TIME + FADE_TIME) {
        fade = 1.0f - (time - BLACK_TIME) * (1.0f / FADE_TIME);
        FADEOVERLAY_SetColor__FUiUcUc((int)(fade * 255.9f) << 24, 0x20, 2);
        GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(1.0f - fade);
        g_gcs.fadeTime = time;
    } else if (g_gcs.fadeTime < BLACK_TIME + FADE_TIME) {
        FADEOVERLAY_SetColor__FUiUcUc(0x00FFFFFF, 0x20, 2);
        GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(1.0f);
        g_gcs.fadeTime = time;
    }

    MOBY_RegisterPostUpdateCallback__FP4MobyPFP4Moby_v(self, GCS_PostUpdateCallback__FP4Moby);
    MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(self, GCS_PreDrawCallback__FP4Moby, 0);
    DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(7, GCS_DrawBeforeMobysCallback__F10DRAW_LayerPv, self);
    MOBY_RegisterDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(self, GCS_DrawBeforeMobysCallback__FP4Moby, 0);
    MOBY_RegisterDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(self, GCS_DrawAfterMobysCallback__FP4Moby, 1);
    DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(0x1D, GCSHDR_Render__F10DRAW_LayerPv, 0);

    GCS_LevelUpdate__Fv();
    LWANIM_PreUpdate__Fv();
    GCSWORLD_PreUpdate__Fv();
    GCS_RailUpdate__Fv();
    GCSWORLD_Clear__Fv();
    GCSWORLD_UpdateEnvironment__Fv();

    Copy(&D_L24_003A2ED8, &D_L24_003A3060.velocity);
    speed = g_gcs.speed * 4.0f + 1.0f;
    Scale(&drag, speed * -Length(&D_L24_003A3060.velocity), &D_L24_003A3060.forward);
    GCSPAR_StreckSetDragMotion__FRC4VEC3(&drag);

    GCS_EntitySpawnerUpdate__Fv();
    GCS_SpeckEmitterUpdate__Fv();
    GCSASTEROID_Update__Fv();
    GCSHIP_Update__Fv();
    if (g_looping && GCSMEGAROCK_GetActiveCount__Fv() == 0 && IsOtherState(4)) {
        GCS_EntityReset__Fv();
        GCS_QueueCompleteLevel__Fv();
    }
    GCSPAR_Update__Fv();
    GCSPICKUP_Update__Fv();
    GCS_HudUpdate__Fv();
    GCSSOUND_Update__Fv();
    CAMSHAKE_SetDistanceScale__Ff(0.25f);
    GCS_GameStateUpdate__Fv();
    PROFILER_EndBlock__FPCc("GCS_Update");
}
