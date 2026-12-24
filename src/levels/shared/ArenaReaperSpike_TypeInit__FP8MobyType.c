/* ArenaReaperSpike_TypeInit__FP8MobyType -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the effects and the ribbon system of the spikes, records the range of spike
 * objects and looks up their sounds.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    int numMobys; /* 0x3C */
} MobyType;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

extern int D_L03_003501C8;
extern int g_aReaperSpike_ribbonSys[];
extern MobyLink D_L03_002950CC;
extern MobyLink D_L03_002950D0;
extern SoundHandle D_L03_003D7718[];
extern const unsigned int D_L03_002D59C8[];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zwrite, int colorKey, int alphaKey, int bloom, int blend);
extern void PROJECTILE_TrackMobyType__FP8MobyType(MobyType *type);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SoundHandle *handles, unsigned int bank, const unsigned int *ids, int count);

void ArenaReaperSpike_TypeInit__FP8MobyType(MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x28);
    g_aReaperSpike_ribbonSys[0] = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(0x10, D_L03_003501C8, 0, 0, 0, 0, 3);
    D_L03_002950CC.moby = type->mobys;
    D_L03_002950D0.moby = type->mobys + type->numMobys;
    PROJECTILE_TrackMobyType__FP8MobyType(type);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D7718, 0xA88AD241, D_L03_002D59C8, 3);
}
