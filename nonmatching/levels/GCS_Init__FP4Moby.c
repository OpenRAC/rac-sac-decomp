/* GCS_Init__FP4Moby -- 380 bytes. LEVEL24.REL 0x0BDAD0 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xD6; 4 of 95 words differ.
 * Structure, call order, globals and stack frame match. Only the registers
 * holding the global base pointer and its offset form pointer are swapped
 * around the construction of the two-element missile form pair: retail
 * keeps the base in v1 and the derived pointer in v0, the attempt uses the
 * opposite pair, with the stores to the stack following suit. Mismatch
 * class: register allocation.
 *
 * Level initialisation for the Galactic Combat Sequence: on the first run
 * it reserves memory, builds models, curves, sectors, sounds and entity
 * tables, registers missile and bomb forms, and runs the remaining init
 * calls; every run then resets the sequence state and returns success.
 *
 * Reopen with the pair filled in the opposite element order or built
 * directly as the argument aggregate without the intermediate temporary,
 * since the temporary copy is the likeliest thing deciding which temporary
 * register gets the base.
 */
typedef struct Moby Moby;

typedef struct FormPair {
    char *form[2];
} FormPair;

extern unsigned char g_moby_firstInit;
extern unsigned char g_update_drawTies;
extern unsigned char g_update_deferredRender;
extern unsigned char g_update_levelPostRender;
extern char *g_gcs;

extern void GCS_LevelInit__Fv(void);
extern void GCSWORLD_Init__Fi(int);
extern void ACTOR_ReserveMemory__Fii(int, int);
extern void DRAW_ReserveMemory__FUiUiUi(unsigned int, unsigned int, unsigned int);
extern void PAR_ReserveMemory__Fi(int);
extern void ANIM_ReserveJointMatrixMemory__Fi(int);
extern void GCS_CreateParticleSystems__Fv(void);
extern int GCS_InitModels__Fv(void);
extern void GCS_WaveLoadMobys__Fv(void);
extern int GCS_InitCurves__FP9CurveLink(char *);
extern void GCSWORLD_CreateSectors__Fv(void);
extern void GCSSOUND_Init__Fv(void);
extern void GCSASTEROID_Init__Fv(void);
extern void GCSPICKUPMODEL_Init__Fv(void);
extern void GCS_RewardInit__Fv(void);
extern void LWMODEL_ReserveMemory__FUi(unsigned int);
extern void GCS_MissileInit__FPCPC8MobyForm(void *);
extern void GCS_BombInit__FPCPC8MobyForm(void *);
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
    char *curves = *(char **)((char *)self + 0x54);
    FormPair missile;
    FormPair pending;
    char *bombForm;

    g_update_drawTies = 0;
    g_update_deferredRender = 0;
    g_update_levelPostRender = 0;

    if (g_moby_firstInit != 0) {
        GCS_LevelInit__Fv();
        GCSWORLD_Init__Fi(0x2000);
        ACTOR_ReserveMemory__Fii(0x60, 0x4000);
        DRAW_ReserveMemory__FUiUiUi(0x200, 0x180000, 0x80000);
        PAR_ReserveMemory__Fi(0x190000);
        ANIM_ReserveJointMatrixMemory__Fi(0x20000);
        GCS_CreateParticleSystems__Fv();
        if (GCS_InitModels__Fv() == 0) {
            return 0;
        }
        GCS_WaveLoadMobys__Fv();
        if (GCS_InitCurves__FP9CurveLink(curves) == 0) {
            return 0;
        }
        GCSWORLD_CreateSectors__Fv();
        GCSSOUND_Init__Fv();
        GCSASTEROID_Init__Fv();
        GCSPICKUPMODEL_Init__Fv();
        GCS_RewardInit__Fv();
        LWMODEL_ReserveMemory__FUi(0x800);

        pending.form[0] = g_gcs;
        pending.form[1] = g_gcs + 0x34;
        missile = pending;
        GCS_MissileInit__FPCPC8MobyForm(&missile);

        bombForm = g_gcs + 0x68;
        GCS_BombInit__FPCPC8MobyForm(&bombForm);

        GCS_EntityInit__Fv();
        GCSENEMY_Init__Fv();
        GCS_EntitySpawnerInit__Fv();
        GCS_RefreshWaveEmitters__Fv();
        GCSHDR_Init__Fv();
        GCS_RailReset__Fv();
        GCSHIP_Init__Fv();
        *(int *)((char *)&g_gcs + 0x18) = -1;
        GCS_TestInit__Fv();
        GCSWORLD_PostInit__Fv();
    }
    GCS_Reset__Fv();
    return 1;
}
