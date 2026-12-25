/* Init__9PunchCard -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the materials of the three punch cards and takes the scale of the cards
 * from a table indexed by the type of the active player. Level 27 multiplies it by
 * the cowboy scale.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PunchCard {
    char pad_00[8];
    unsigned int materials[3];              /* 0x08 */
    VEC3 pos;                               /* 0x14 */
    int timer;                              /* 0x20 */
    float scale;                            /* 0x24 */
    float angle;                            /* 0x28 */
    int index;                              /* 0x2C */
} PunchCard;

typedef struct PlayerInfo {
    char pad_00[0x44];
    int playerType;                         /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_000[0x574];
    PlayerInfo *info;                       /* 0x574 */
} PLAYER;

extern int D_L01_002AEB90[];
extern float D_L01_002AEBA0[];
extern float D_L01_0026CEF4;
extern int g_ParticleTextureHandles[];
extern PLAYER *g_pActivePlayer;
extern int G_levelId;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern float GCP_GetCowboyScale__Fv(void);

void Init__9PunchCard(PunchCard *self)
{
    unsigned int material;
    int i;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x1E, 0, 0, 1, 1, 1, 0, 1, 10, 0);
    for (i = 0; i < 3; i++) {
        self->materials[i] = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[D_L01_002AEB90[i]]);
    }
    D_L01_0026CEF4 = D_L01_002AEBA0[g_pActivePlayer->info->playerType];
    if (G_levelId == 27) {
        D_L01_0026CEF4 *= GCP_GetCowboyScale__Fv();
    }
}
