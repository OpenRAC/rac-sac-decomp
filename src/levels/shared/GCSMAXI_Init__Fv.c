/* GCSMAXI_Init__Fv -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the maxi's engine jet, creates its actor troupe, animated model and
 * fragment troupes, and resets them.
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

typedef struct MobyForm {
    int unk_00;                             /* 0x00 */
    const void *geom;                       /* 0x04 */
    int unk_08[11];
} MobyForm;

typedef struct GCS_Forms {
    MobyForm unk_00[4];                     /* 0x000 */
    MobyForm maxi;                          /* 0x0D0 */
    MobyForm maxiFrags[4];                  /* 0x104 */
} GCS_Forms;

typedef struct MaxiTroupe {
    char actors[0x1C];                      /* 0x00 */
    LWMODEL_Material material;              /* 0x1C */
    LWMODEL_File model;                     /* 0x20 */
    LWANIM_File anim;                       /* 0x34 */
    LWANIM_Table table;                     /* 0x3C */
    GCSFRAG_Troupe frags[4];                /* 0x44 */
} MaxiTroupe;

extern char D_L24_0035AF28[];
extern char D_L24_0025BB68[];
extern char D_L24_0025B8A8[];
extern const LWANIM_StateInfo D_L24_0025B860[1];
extern MaxiTroupe D_L24_003A4870;
extern LWANIM_State D_L24_003A4A58[1];
extern GCS_Forms *g_gcs;

extern void JET_EffectRegister__FP16JET_EffectConfig(void *config);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(LWMODEL_Material *material, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(LWMODEL_Material *material);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const void *geom);
extern void LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(LWMODEL_File *model, LWANIM_File *anim, const MobyForm *form);
extern void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(LWANIM_State *state, const LWANIM_File *anim, const LWANIM_StateInfo *info, int count);
extern void LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(LWANIM_Table *table, LWANIM_State *states, int count);
extern void GCSFRAG_CreateTroupeFromForm__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC8MobyForm(GCSFRAG_Troupe *troupe, const LWMODEL_Material *material, const void *config, const MobyForm *form);
extern void GCSMAXI_Reset__Fv(void);

void GCSMAXI_Init__Fv(void)
{
    LWMODEL_Material material;
    const MobyForm *form;
    int i;
    unsigned int j;

    JET_EffectRegister__FP16JET_EffectConfig(D_L24_0035AF28);
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L24_003A4870.actors, D_L24_0025BB68);
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&material, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(&material);
    form = &g_gcs->maxi;
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&D_L24_003A4870.material, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(&D_L24_003A4870.material);
    LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&D_L24_003A4870.model, form->geom);
    LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(&D_L24_003A4870.model, &D_L24_003A4870.anim, form);
    for (i = 0; i < 1; i++) {
        const LWANIM_StateInfo *info = &D_L24_0025B860[i];

        LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(&D_L24_003A4A58[i], &D_L24_003A4870.anim, info, 1);
    }
    LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(&D_L24_003A4870.table, D_L24_003A4A58, 1);
    for (j = 0; j < 4; j++) {
        const MobyForm *fragForm = &g_gcs->maxiFrags[j];

        GCSFRAG_CreateTroupeFromForm__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC8MobyForm(&D_L24_003A4870.frags[j], &D_L24_003A4870.material, D_L24_0025B8A8, fragForm);
    }
    GCSMAXI_Reset__Fv();
}
