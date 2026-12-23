/* CrystalGroundShard_InitType__FP8MobyType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the debris system the crystal shards break into and looks up their
 * two sounds.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char data[8];          /* 0x00 */
} SOUND_ASSET_HANDLE;

extern int D_L03_00350254;
extern float D_L03_00295430;        /* debris system number */
extern SOUND_ASSET_HANDLE D_L03_003DA628;
extern SOUND_ASSET_HANDLE D_L03_003DA630;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern int DEBRIS_RegisterParticleSystem__FUi(unsigned int material);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void CrystalGroundShard_InitType__FP8MobyType(struct MobyType *type)
{
    D_L03_00295430 = DEBRIS_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, D_L03_00350254, 0, 1, 1, 1, 1, 3, 0, 0));
    LoadSound(&D_L03_003DA628, 0x36919224, 0x1E889A74);
    LoadSound(&D_L03_003DA630, 0x36919224, 0xBD95F55B);
}
