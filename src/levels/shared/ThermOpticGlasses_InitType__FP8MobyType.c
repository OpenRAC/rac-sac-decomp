/* ThermOpticGlasses_InitType__FP8MobyType -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the targets of the level, then sets up the textures and the sounds of
 * the glasses.
 */

typedef struct Moby { char bytes[0x80]; } Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                           /* 0x3C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE { int bank, sound; } SOUND_ASSET_HANDLE;

typedef struct MobyRef { Moby *moby; } MobyRef;

extern MobyRef D_L01_0026CAEC;
extern MobyRef D_L01_0026CAF0;
extern unsigned int D_L01_003B0DC0;
extern int D_L01_0026CAD8;
extern int D_L01_0026CADC;
extern SOUND_ASSET_HANDLE D_L01_003B0D88[];
extern const unsigned int D_L01_002ADEE0[];
extern int g_ParticleTextureHandles[];
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void ThermOpticGlasses_InitType__FP8MobyType(MobyType *type)
{
    MobyType *targets = MOBY_GetType__FUi(0x60DF5114);

    if (targets != 0) {
        D_L01_0026CAEC.moby = targets->mobys;
        D_L01_0026CAF0.moby = D_L01_0026CAEC.moby + targets->numMobys;
    }
    D_L01_003B0DC0 = DRAW_SetMaterialTexHandle__FUii(D_L01_003B0DC0, g_ParticleTextureHandles[318]);
    D_L01_0026CAD8 = g_ParticleTextureHandles[273];
    D_L01_0026CADC = g_ParticleTextureHandles[53];
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L01_003B0D88, 0x0894ECC6, D_L01_002ADEE0, 7);
}
