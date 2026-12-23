/* GCS_Init__FP4Moby -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the giant Clank level: on the first run reserves its memory and initialises
 * every subsystem, then resets the game state.
 */

typedef struct MobyForm {
    char pad_00[0x34];
} MobyForm;

typedef struct CurveLink CurveLink;

typedef struct Moby {
    char pad_00[0x54];
    CurveLink *params;              /* 0x54 */
} Moby;

typedef struct GCS_Globals {
    const MobyForm *forms;          /* 0x00 */
    char pad_04[0x14];
    int unk_18;                     /* 0x18 */
} GCS_Globals;

extern unsigned char g_moby_firstInit;
extern unsigned char g_update_drawTies;
extern unsigned char g_update_levelPostRender;
extern unsigned char g_update_deferredRender;
extern GCS_Globals g_gcs;

extern void GCS_LevelInit__Fv(void);
extern void GCSWORLD_Init__Fi(int size);
extern void ACTOR_ReserveMemory__Fii(int count, int size);
extern void DRAW_ReserveMemory__FUiUiUi(unsigned int a, unsigned int b, unsigned int c);
extern void PAR_ReserveMemory__Fi(int size);
extern void ANIM_ReserveJointMatrixMemory__Fi(int size);
extern int GCS_InitModels__Fv(void);
extern int GCS_InitCurves__FP9CurveLink(CurveLink *curves);
extern void LWMODEL_ReserveMemory__FUi(unsigned int size);
extern void GCS_MissileInit__FPCPC8MobyForm(const MobyForm *const *forms);
extern void GCS_BombInit__FPCPC8MobyForm(const MobyForm *const *forms);
extern void GCS_CreateParticleSystems__Fv(void);
extern void GCS_WaveLoadMobys__Fv(void);
extern void GCSWORLD_CreateSectors__Fv(void);
extern void GCSSOUND_Init__Fv(void);
extern void GCSASTEROID_Init__Fv(void);
extern void GCSPICKUPMODEL_Init__Fv(void);
extern void GCS_RewardInit__Fv(void);
extern void GCS_EntityInit__Fv(void);
extern void GCSENEMY_Init__Fv(void);
extern void GCS_EntitySpawnerInit__Fv(void);
extern void GCS_RefreshWaveEmitters__Fv(void);
extern void GCSHDR_Init__Fv(void);
extern void GCS_RailReset__Fv(void);
extern void GCSHIP_Init__Fv(void);
extern void GCS_TestInit__Fv(void);
extern void GCSWORLD_PostInit__Fv(void);
extern void GCS_Reset__Fv(void);

int GCS_Init__FP4Moby(Moby *self)
{
    CurveLink *curves = self->params;

    g_update_drawTies = 0;
    g_update_deferredRender = 0;
    g_update_levelPostRender = 0;
    if (g_moby_firstInit) {
        GCS_LevelInit__Fv();
        GCSWORLD_Init__Fi(0x2000);
        ACTOR_ReserveMemory__Fii(0x60, 0x4000);
        DRAW_ReserveMemory__FUiUiUi(0x200, 0x180000, 0x80000);
        PAR_ReserveMemory__Fi(0x190000);
        ANIM_ReserveJointMatrixMemory__Fi(0x20000);
        GCS_CreateParticleSystems__Fv();
        if (!GCS_InitModels__Fv())
            return 0;
        GCS_WaveLoadMobys__Fv();
        if (!GCS_InitCurves__FP9CurveLink(curves))
            return 0;
        GCSWORLD_CreateSectors__Fv();
        GCSSOUND_Init__Fv();
        GCSASTEROID_Init__Fv();
        GCSPICKUPMODEL_Init__Fv();
        GCS_RewardInit__Fv();
        LWMODEL_ReserveMemory__FUi(0x800);
        {
            const MobyForm *missileForms[2] = { &g_gcs.forms[0], &g_gcs.forms[1] };

            GCS_MissileInit__FPCPC8MobyForm(missileForms);
        }
        {
            const MobyForm *bombForms[1] = { &g_gcs.forms[2] };

            GCS_BombInit__FPCPC8MobyForm(bombForms);
        }
        GCS_EntityInit__Fv();
        GCSENEMY_Init__Fv();
        GCS_EntitySpawnerInit__Fv();
        GCS_RefreshWaveEmitters__Fv();
        GCSHDR_Init__Fv();
        GCS_RailReset__Fv();
        GCSHIP_Init__Fv();
        g_gcs.unk_18 = -1;
        GCS_TestInit__Fv();
        GCSWORLD_PostInit__Fv();
    }
    GCS_Reset__Fv();
    return 1;
}
