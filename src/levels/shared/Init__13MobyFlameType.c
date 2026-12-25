/* Init__13MobyFlameType -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the burning effects and registers the particle systems
 * of the default effect: two fires, the dripping fire and its firecracker, whose
 * kind is set to 6 when a field of a structure of the active player is zero.
 */

typedef struct GENPAR_MobyFlameFireConfig GENPAR_MobyFlameFireConfig;

/* One of the two fires of an effect. */
typedef struct MobyFlameFire {
    int system;                             /* 0x00 */
    const GENPAR_MobyFlameFireConfig *config; /* 0x04 */
    float maxRate;                          /* 0x08 */
    float minRate;                          /* 0x0C */
} MobyFlameFire;

typedef struct MobyFlameEffect {
    MobyFlameFire fires[2];                 /* 0x00 */
    int firecracker;                        /* 0x20 */
} MobyFlameEffect;

typedef struct PlayerData {
    char pad_00[0x44];
    int unk_44;                             /* 0x44 */
} PlayerData;

typedef struct PLAYER {
    char pad_00[0x574];
    PlayerData *unk_574;                   /* 0x574 */
} PLAYER;

typedef struct DRIPPYFIRE_ID {
    unsigned int fire;                      /* 0x00 */
    unsigned int drip;                      /* 0x04 */
} DRIPPYFIRE_ID;

extern char D_L01_003B3080[];
extern const char D_L01_002AF308[];
extern GENPAR_MobyFlameFireConfig D_L01_0026CE60;
extern DRIPPYFIRE_ID D_L01_003B30A0;
extern MobyFlameEffect G_mobyFlameDefaultEffect;
extern int g_ParticleTextureHandles[];
extern PLAYER *g_pActivePlayer;
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GENPAR_MobyFlameFireRegister__FUi(unsigned int material);
extern void GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(GENPAR_MobyFlameFireConfig *config, unsigned int material);
extern DRIPPYFIRE_ID DrippyFire_RegisterParticleSystem__FUiUi(unsigned int fire, unsigned int drip);
extern void FIRECRACKER_Register__F28FIRECRACKER_NoSmokeBuiltinID(int id);

static __inline__ void SetId(DRIPPYFIRE_ID *out, DRIPPYFIRE_ID id)
{
    *out = id;
}

void Init__13MobyFlameType(void *self)
{
    unsigned int first;
    unsigned int second;
    unsigned int dripFire;

    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L01_003B3080, D_L01_002AF308);
    first = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[82], 0, 0, 0, 0, 0, 2, 10, 0);
    second = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[85], 0, 0, 0, 0, 0, 2, 10, 0);
    G_mobyFlameDefaultEffect.fires[0].system = GENPAR_MobyFlameFireRegister__FUi(first);
    GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(&D_L01_0026CE60, first);
    G_mobyFlameDefaultEffect.fires[1].system = GENPAR_MobyFlameFireRegister__FUi(second);
    if (g_pActivePlayer->unk_574->unk_44 == 0) {
        G_mobyFlameDefaultEffect.firecracker = 6;
    }
    dripFire = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[87], 0, 0, 1, 1, 0, 3, 10, 0);
    SetId(&D_L01_003B30A0, DrippyFire_RegisterParticleSystem__FUiUi(dripFire,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, g_ParticleTextureHandles[81], 0, 0, 1, 1, 0, 1, 10, 0)));
    if (G_mobyFlameDefaultEffect.firecracker != -1) {
        FIRECRACKER_Register__F28FIRECRACKER_NoSmokeBuiltinID(G_mobyFlameDefaultEffect.firecracker);
    }
}
