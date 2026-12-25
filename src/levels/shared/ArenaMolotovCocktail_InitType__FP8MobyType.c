/* ArenaMolotovCocktail_InitType__FP8MobyType -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the particles of the molotov cocktails, remembers where their objects begin and
 * end, and finds their sound.
 */

typedef struct Moby {
    char data[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyPointer {
    Moby *moby;                     /* 0x00 */
} MobyPointer;

extern MobyPointer D_L03_00294DCC;
extern MobyPointer D_L03_00294DD0;
extern SOUND_ASSET_HANDLE D_L03_003D6EE8[];
extern const unsigned int D_L03_002D54A8[];

extern void ArenaMolotovCocktail_InitParticles__Fv(void);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank,
                                                             const unsigned int *ids, int count);

void ArenaMolotovCocktail_InitType__FP8MobyType(MobyType *type)
{
    ArenaMolotovCocktail_InitParticles__Fv();
    D_L03_00294DCC.moby = type->mobys;
    D_L03_00294DD0.moby = type->mobys + type->numMobys;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D6EE8, 0xCA00C51D, D_L03_002D54A8, 1);
}
