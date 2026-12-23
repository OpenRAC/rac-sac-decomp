/* CrateHealth_TypeInit__FP8MobyType -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the health crate type: creates and registers its troupe and looks up
 * the sound it uses.
 */

struct MobyType;
struct SOUND_ASSET_HANDLE;
struct CrateShared_Config;

typedef struct CrateShared_Troupe {
    char pad_00[0x50];
    unsigned char field_50;                 /* 0x50 */
} CrateShared_Troupe;

extern CrateShared_Troupe g_crateHealth;
extern const struct CrateShared_Config D_L01_002AB720;
extern struct SOUND_ASSET_HANDLE D_L01_003ACAD8;
extern const unsigned int D_L01_002AB718[];

extern void CrateShared_Register__Fv(void);
extern void CrateShared_HackCrateCollision__FP8MobyType(struct MobyType *type);
extern void CrateShared_TroupeCreate__FP18CrateShared_TroupePC18CrateShared_ConfigPC8MobyType(
    CrateShared_Troupe *troupe, const struct CrateShared_Config *config, const struct MobyType *type);
extern void CrateShared_TroupeRegister__FP18CrateShared_Troupe(CrateShared_Troupe *troupe);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void CrateHealth_TypeInit__FP8MobyType(struct MobyType *type)
{
    g_crateHealth.field_50 = 0;
    CrateShared_Register__Fv();
    CrateShared_HackCrateCollision__FP8MobyType(type);
    CrateShared_TroupeCreate__FP18CrateShared_TroupePC18CrateShared_ConfigPC8MobyType(&g_crateHealth, &D_L01_002AB720, type);
    CrateShared_TroupeRegister__FP18CrateShared_Troupe(&g_crateHealth);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L01_003ACAD8, 0x189A6DE7, D_L01_002AB718, 1);
}
