/* GBEmitter_InitType__FP8MobyType -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material and the electric system of the emitter's beams and looks
 * up the beam sound.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];         /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct ElectricSettings {
    char pad_00[0x10];
    unsigned int system;            /* 0x10 */
} ElectricSettings;

extern int D_L28_002B3424;
extern ElectricSettings D_L28_00204E08;
extern SOUND_ASSET_HANDLE D_L28_00338DA0;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int Electric_RegisterSystem__FUi(unsigned int material);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank,
                                    unsigned int id);

/* Looks up a sound of a bank. */
static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

/* Creates the electric system that draws with a material. */
static __inline__ void RegisterElectricity(ElectricSettings *settings, unsigned int material)
{
    settings->system = Electric_RegisterSystem__FUi(material);
}

void GBEmitter_InitType__FP8MobyType(struct MobyType *type)
{
    RegisterElectricity(&D_L28_00204E08,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, D_L28_002B3424, 0, 1, 1, 0, 1, 3, 6, 0));
    LoadSound(&D_L28_00338DA0, 0x6DBE0EA3, 0xB55ACD91);
}
