/* Init__15OrbnauticusType -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates what all Orbnauticus effects share: the additive material, the troupe the
 * effects are taken from, and the handle of their sound.
 * The pointer that the sound lookup returns is not used.
 */

typedef struct ACTOR_Type ACTOR_Type;
typedef struct OrbnauticusType OrbnauticusType;

typedef struct ACTOR_Troupe {
    char pad_00[0x1C];
} ACTOR_Troupe;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char data[8];
} SOUND_ASSET_HANDLE;

extern int D_L15_00311E98;
extern unsigned int D_L15_0039E3B4;
extern ACTOR_Troupe D_L15_0039E398;
extern const ACTOR_Type D_L15_0029B8F0;
extern SOUND_ASSET_HANDLE D_L15_0039B748;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe, const ACTOR_Type *type);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Init__15OrbnauticusType(OrbnauticusType *self)
{
    D_L15_0039E3B4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, D_L15_00311E98, 0, 0, 1, 0, 1, 3, 2, 0);
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L15_0039E398, &D_L15_0029B8F0);
    LoadSound(&D_L15_0039B748, 0x6DBE0EA3, 0x866EDAD7);
}
