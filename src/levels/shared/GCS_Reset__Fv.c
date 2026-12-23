/* GCS_Reset__Fv -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the whole chain of subsystem resets for the giant Clank stage and then
 * clears the state block fields that the chain does not reach.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F7A90.c.
 */

typedef struct GCS_State {
    char pad_00000[0x1C];
    unsigned char field_1C;        /* 0x0001C */
    char pad_0001D[0x4401F];
    unsigned char field_4403C;     /* 0x4403C */
    char pad_4403D[3];
    int field_44040;               /* 0x44040 */
    char pad_44044[8];
    float field_4404C;             /* 0x4404C */
    char pad_44050[0x20];
    float field_44070;             /* 0x44070 */
} GCS_State;

extern GCS_State g_gcs;
extern unsigned int g_gcs_curtextId;
extern char g_RENDEREFFECT_BLOOM_enabled;

extern void GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(float volume);
extern void GCSSOUND_Reset__Fv(void);
extern void GCSPAR_Reset__Fv(void);
extern void GCSPICKUP_Reset__Fv(void);
extern void GCS_LevelReset__Fv(void);
extern void GCS_EntitySpawnerReset__Fv(void);
extern void GCS_RailReset__Fv(void);
extern void GCS_EntityReset__Fv(void);
extern void GCS_ResetModels__Fv(void);
extern void GCS_ResetCurves__Fv(void);
extern void GCSENEMY_Reset__Fv(void);
extern void GCSHIP_Reset__Fv(void);
extern void GCS_CAM_Reset__Fv(void);
extern void GCSASTEROID_Reset__Fv(void);
extern void GCSPICKUPMODEL_Reset__Fv(void);
extern void GCS_RewardReset__Fv(void);
extern void GCS_HudReset__Fv(void);

void GCS_Reset__Fv(void)
{
    GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(0.0f);
    GCSSOUND_Reset__Fv();
    GCSPAR_Reset__Fv();
    GCSPICKUP_Reset__Fv();
    GCS_LevelReset__Fv();
    GCS_EntitySpawnerReset__Fv();
    GCS_RailReset__Fv();
    GCS_EntityReset__Fv();
    GCS_ResetModels__Fv();
    GCS_ResetCurves__Fv();
    GCSENEMY_Reset__Fv();
    GCSHIP_Reset__Fv();
    GCS_CAM_Reset__Fv();
    GCSASTEROID_Reset__Fv();
    GCSPICKUPMODEL_Reset__Fv();
    GCS_RewardReset__Fv();
    GCS_HudReset__Fv();
    g_RENDEREFFECT_BLOOM_enabled = 0;
    g_gcs.field_4403C = 1;
    g_gcs.field_1C = 0;
    g_gcs.field_4404C = 0.0f;
    g_gcs.field_44070 = 1.0f;
    g_gcs.field_44040 = 0;
    g_gcs_curtextId = 0xFFFFFFFF;
}
