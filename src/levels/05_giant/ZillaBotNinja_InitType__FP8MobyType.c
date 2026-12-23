/* ZillaBotNinja_InitType__FP8MobyType -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the trigger and the mobys that the ninja controller refers to, remembers the
 * building type, loads the sounds and registers the blast of an exploding ninja.
 */

struct Trigger;
struct Moby;

typedef struct TriggerLink {
    struct Trigger *trigger;        /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct ControllerParams {
    char pad_00[0x2C];
    TriggerLink area;               /* 0x2C */
    MobyLink field_30;              /* 0x30 */
    MobyLink enemyController;       /* 0x34 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;       /* 0x54 */
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct BLAST_EmitterConfig;
struct BLAST_GroupConfig;

extern struct Trigger *D_L05_00203864;
extern Moby *D_L05_00203868;
extern Moby *D_L05_0020386C;
extern MobyType *D_L05_00203870;
extern int D_L05_00203874;
extern int g_ParticleTextureHandles[];
extern SOUND_ASSET_HANDLE D_L05_00336CA8;
extern SOUND_ASSET_HANDLE D_L05_00336CB0;
extern struct BLAST_EmitterConfig g_zbn_blast_emit_config;
extern struct BLAST_GroupConfig g_zbn_blast_group_config;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int BLAST_RegisterSystem__FUi(unsigned int material);
extern void BLAST_RefreshConfig__FP19BLAST_EmitterConfig(struct BLAST_EmitterConfig *config);
extern void BLAST_RefreshConfig__FP17BLAST_GroupConfig(struct BLAST_GroupConfig *config);

/* Looks a sound up in its bank and stores the handle. */
static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void ZillaBotNinja_InitType__FP8MobyType(MobyType *self)
{
    ControllerParams *params = MOBY_GetType__FUi(0xDE9FDF43)->mobys->params;

    MOBY_InitTriggerLink__FP11TriggerLink(&params->area);
    D_L05_00203864 = params->area.trigger;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->field_30, 0);
    D_L05_00203868 = params->field_30.moby;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->enemyController, 0);
    D_L05_0020386C = params->enemyController.moby;
    D_L05_00203870 = MOBY_GetType__FUi(0x6A1829C9);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(13);
    LoadSound(&D_L05_00336CA8, 0x6DBE0EA3, 0x5135BDAC);
    LoadSound(&D_L05_00336CB0, 0xDE9FDF43, 0x89F5441F);
    D_L05_00203874 = BLAST_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[99], 0, 0, 0, 1, 0, 1, 0, 0));
    BLAST_RefreshConfig__FP19BLAST_EmitterConfig(&g_zbn_blast_emit_config);
    BLAST_RefreshConfig__FP17BLAST_GroupConfig(&g_zbn_blast_group_config);
}
