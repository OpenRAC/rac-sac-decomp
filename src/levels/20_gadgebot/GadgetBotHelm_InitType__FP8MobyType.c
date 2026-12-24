/* GadgetBotHelm_InitType__FP8MobyType -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up what all gadgebot helms share: the physics of their fall, the spark
 * particles and the spark sound.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SOUND_ASSET_HANDLE;

extern struct MobyType *D_L20_002069F4;
extern char D_L20_0033ABB8[];
extern unsigned short D_L20_0033ABE8[];
extern SOUND_ASSET_HANDLE D_L20_0033AA20;
extern char D_L20_00206A08[];
extern int D_L20_002B5120;
extern int D_L20_002069F8;

extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(void *t, unsigned short *value, unsigned int first, int other, unsigned int second, int extra);
extern void BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(void *cfg);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void GadgetBotHelm_InitType__FP8MobyType(struct MobyType *type)
{
    D_L20_002069F4 = type;
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(D_L20_0033ABB8, D_L20_0033ABE8, 2, 3, 4, 8);
    BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(D_L20_00206A08);
    D_L20_002069F8 = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            24, D_L20_002B5120, 0, 0, 0, 1, 0, 2, 0, 0));
    LoadSound(&D_L20_0033AA20, 0x6DBE0EA3, 0x41D6A4DC);
}
