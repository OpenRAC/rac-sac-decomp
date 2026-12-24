/* ArenaSpiderbotShot_InitType__FP8MobyType -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the shot type: its materials, smoke particles and firecracker, the
 * range of its mobys and its sounds, which are looked up under another id on level 29.
 */

struct SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    int numMobys; /* 0x3C */
} MobyType;

typedef struct MobyPointer {
    Moby *moby; /* 0x00 */
} MobyPointer;

extern int g_ParticleTextureHandles[];
extern unsigned int g_ASBShotSmoke_mat;
extern unsigned int g_ASBShotBullet_mat;
extern unsigned int g_ASBShotCore_mat;
extern int D_L03_002951C4;
extern MobyPointer D_L03_002951BC;
extern MobyPointer D_L03_002951C0;
extern int G_levelId;
extern char D_L03_003D8050[];
extern const unsigned int D_L03_002D5FC8[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void PROJECTILE_TrackMobyType__FP8MobyType(MobyType *type);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void ArenaSpiderbotShot_InitType__FP8MobyType(MobyType *type)
{
    g_ASBShotSmoke_mat = DRAW_SetMaterialTexHandle__FUii(g_ASBShotSmoke_mat, g_ParticleTextureHandles[125]);
    D_L03_002951C4 = Smoke_RegisterParticleSystem__FUi(g_ASBShotSmoke_mat);
    g_ASBShotBullet_mat = DRAW_SetMaterialTexHandle__FUii(g_ASBShotBullet_mat, g_ParticleTextureHandles[298]);
    g_ASBShotCore_mat = DRAW_SetMaterialTexHandle__FUii(g_ASBShotCore_mat, g_ParticleTextureHandles[22]);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(9);
    D_L03_002951BC.moby = type->mobys;
    D_L03_002951C0.moby = type->mobys + type->numMobys;
    PROJECTILE_TrackMobyType__FP8MobyType(type);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L03_003D8050,
        G_levelId == 29 ? 0x09E658AD : 0x24446D92, D_L03_002D5FC8, 1);
}
