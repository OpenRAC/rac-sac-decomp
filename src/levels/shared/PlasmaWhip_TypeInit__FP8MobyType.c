/* PlasmaWhip_TypeInit__FP8MobyType -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the two line systems of the plasma whip, sets up the shared
 * particle systems and looks up the sounds of the weapon.
 */

struct MobyType;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef int (*LineUpdateFn)(void *, int, const struct PAR_Group *,
    const struct PAR_UpdateAndTesselateContext *);

extern int g_ParticleTextureHandles[];
extern int D_L03_00295EB8[2];
extern SOUND_ASSET_HANDLE D_L03_003DA720[8];
extern SOUND_ASSET_HANDLE D_L03_003DA760;
extern const unsigned int D_L03_002D79A8[];

extern int PlasmaWhip_LineUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *, int, const struct PAR_Group *, const struct PAR_UpdateAndTesselateContext *);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorkey, int bloom, int blend, LineUpdateFn update);
extern void PlasmaWhipShared_InitSystems__Fv(void);
extern void PAR_ReserveMemory__Fi(int size);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out,
    unsigned int bank, const unsigned int *ids, int count);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void PlasmaWhip_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L03_00295EB8[0] = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        24, g_ParticleTextureHandles[7], 0, 1, 0, 3,
        PlasmaWhip_LineUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L03_00295EB8[1] = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        25, g_ParticleTextureHandles[20], 0, 1, 0, 3,
        PlasmaWhip_LineUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    PlasmaWhipShared_InitSystems__Fv();
    PAR_ReserveMemory__Fi(0x80000);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DA720, 0x21E409E4,
        D_L03_002D79A8, 8);
    LoadSound(&D_L03_003DA760, 0xAA2CD93E, 0x8FCE367C);
}
