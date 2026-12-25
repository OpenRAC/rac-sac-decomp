/* GCSTRAWLER_Init__Fv -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the trawler's engine jet, creates its actor troupe, animated model,
 * fragment troupes, tractor laser and dust system, and resets them.
 * The result of the test for an animated model is not used.
 */

typedef struct LWMODEL_Material {
    int handle;                             /* 0x00 */
} LWMODEL_Material;

typedef struct LWMODEL_File {
    int words[5];
} LWMODEL_File;

typedef struct LWANIM_File {
    int words[2];
} LWANIM_File;

typedef struct LWANIM_Table {
    int words[2];
} LWANIM_Table;

typedef struct LWANIM_State {
    int words[7];
} LWANIM_State;

typedef struct LWANIM_StateInfo {
    int words[4];
} LWANIM_StateInfo;

typedef struct GCSFRAG_Troupe {
    char pad_00[0x68];
} GCSFRAG_Troupe;

typedef struct MGD_Part {
    int words[6];
} MGD_Part;

typedef struct MGD_Parts {
    const MGD_Part *parts;                  /* 0x00 */
} MGD_Parts;

typedef struct MGD_Header {
    int unk_00;
    const MGD_Parts *parts;                 /* 0x04 */
} MGD_Header;

typedef struct MobyForm {
    int unk_00;                             /* 0x00 */
    const void *geom;                       /* 0x04 */
    int unk_08[4];
    const MGD_Header *mgd;                  /* 0x18 */
    int unk_1C[6];
} MobyForm;

typedef struct GCS_Forms {
    MobyForm unk_00[22];                    /* 0x000 */
    MobyForm trawler;                       /* 0x478 */
    MobyForm trawlerFrags;                  /* 0x4AC */
} GCS_Forms;

typedef struct TrawlerTroupe {
    char actors[0x1C];                      /* 0x00 */
    LWMODEL_Material material;              /* 0x1C */
    LWMODEL_File model;                     /* 0x20 */
    LWANIM_File anim;                       /* 0x34 */
    LWANIM_Table table;                     /* 0x3C */
    GCSFRAG_Troupe frags[8];                /* 0x44 */
} TrawlerTroupe;

extern int g_ParticleTextureHandles[];
extern char D_L24_0035C5D8[];
extern char D_L24_0025C638[];
extern char D_L24_0025C250[];
extern const LWANIM_StateInfo D_L24_0025C1F8[1];
extern TrawlerTroupe D_L24_003A5040;
extern LWANIM_State D_L24_003A53C8[1];
extern int D_L24_00224EA0;
extern int D_L24_00224E9C;
extern GCS_Forms *g_gcs;

extern void JET_EffectRegister__FP16JET_EffectConfig(void *config);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(LWMODEL_Material *material, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(LWMODEL_Material *material);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const void *geom);
extern int LWMODEL_IsAnimated__FP10ApeGeomDef(const void *geom);
extern void LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(LWMODEL_File *model, LWANIM_File *anim, const MobyForm *form);
extern void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(LWANIM_State *state, const LWANIM_File *anim, const LWANIM_StateInfo *info, int count);
extern void LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(LWANIM_Table *table, LWANIM_State *states, int count);
extern void GCSFRAG_CreateTroupeFromPart__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefPC8MGD_Part(GCSFRAG_Troupe *troupe, const LWMODEL_Material *material, const void *config, const void *geom, const MGD_Part *part);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DustyLaser_Register__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void GCSTRAWLER_Reset__Fv(void);

static __inline__ void CreateMaterial(LWMODEL_Material *material)
{
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(material, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(material);
}

static __inline__ void CreateFragments(const LWMODEL_Material *material, const MobyForm *form)
{
    const void *geom = form->geom;
    const MGD_Parts *parts = form->mgd->parts;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        GCSFRAG_CreateTroupeFromPart__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefPC8MGD_Part(&D_L24_003A5040.frags[i], material, D_L24_0025C250, geom, &parts->parts[i]);
    }
}

void GCSTRAWLER_Init__Fv(void)
{
    LWMODEL_Material material;
    const MobyForm *form;
    int i;

    JET_EffectRegister__FP16JET_EffectConfig(D_L24_0035C5D8);
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L24_003A5040.actors, D_L24_0025C638);
    CreateMaterial(&material);
    form = &g_gcs->trawler;
    CreateMaterial(&D_L24_003A5040.material);
    LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&D_L24_003A5040.model, form->geom);
    LWMODEL_IsAnimated__FP10ApeGeomDef(form->geom);
    LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(&D_L24_003A5040.model, &D_L24_003A5040.anim, form);
    for (i = 0; i < 1; i++) {
        const LWANIM_StateInfo *info = &D_L24_0025C1F8[i];

        LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(&D_L24_003A53C8[i], &D_L24_003A5040.anim, info, 1);
    }
    LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(&D_L24_003A5040.table, D_L24_003A53C8, 1);
    CreateFragments(&material, &g_gcs->trawlerFrags);
    D_L24_00224EA0 = DustyLaser_Register__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[0x96], 0, 0, 1, 0, 0, 3, 0, 0));
    D_L24_00224E9C = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, g_ParticleTextureHandles[0x107], 0, 0, 1, 1, 0, 3, 10, 0));
    GCSTRAWLER_Reset__Fv();
}
