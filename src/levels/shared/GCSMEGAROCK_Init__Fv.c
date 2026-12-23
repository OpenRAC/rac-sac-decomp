/* GCSMEGAROCK_Init__Fv -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the enemy's troupe: registers its jet effect, loads the model and its
 * animation, builds the animation table and one fragment troupe per model part.
 */

typedef struct LWMODEL_Material {
    int unk_00;
} LWMODEL_Material;

typedef struct Part {
    char pad_00[0x18];
} Part;

typedef struct PartList {
    Part *parts;
} PartList;

typedef struct ModelData {
    int unk_00;
    PartList *list;             /* 0x04 */
} ModelData;

typedef struct MobyForm {
    int unk_00;
    void *geom;                 /* 0x04 */
    char pad_08[0x10];
    ModelData *data;            /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct Globals {
    char pad_000[0x4E0];
    MobyForm form[2];           /* 0x4E0 */
} Globals;

typedef struct FragTroupe {
    char pad_00[0x68];
} FragTroupe;

typedef struct Troupe {
    char actors[0x1C];          /* 0x00 */
    LWMODEL_Material material;  /* 0x1C */
    char model[0x14];           /* 0x20 */
    char anim[8];               /* 0x34 */
    char table[8];              /* 0x3C */
    FragTroupe frag[12];        /* 0x44 */
} Troupe;

typedef struct AnimState {
    char pad_00[0x1C];
} AnimState;

typedef struct AnimStateInfo {
    char pad_00[0x10];
} AnimStateInfo;

extern char D_L24_0035B7B8[];
extern Globals *g_gcs;
extern Troupe D_L24_003A4A78;
extern AnimState D_L24_003A4FA0[1];
extern const char D_L24_0025C070[];
extern const char D_L24_0025BC40[];
extern const AnimStateInfo D_L24_0025BB90[1];

extern void JET_EffectRegister__FP16JET_EffectConfig(char *config);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(void *mat, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(void *mat);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(void *file, const void *geom);
extern int LWMODEL_IsAnimated__FP10ApeGeomDef(void *geom);
extern void LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(void *model, void *anim, const MobyForm *form);
extern void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(AnimState *state, const void *anim, const AnimStateInfo *info, int count);
extern void LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(void *table, AnimState *states, int count);
extern void GCSFRAG_CreateTroupeFromPart__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefPC8MGD_Part(FragTroupe *troupe, const LWMODEL_Material *mat, const void *config, const void *geom, const Part *part);
extern void GCSMEGAROCK_Reset__Fv(void);

void GCSMEGAROCK_Init__Fv(void)
{
    LWMODEL_Material material;

    JET_EffectRegister__FP16JET_EffectConfig(D_L24_0035B7B8);
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L24_003A4A78, D_L24_0025C070);
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&material, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(&material);

    {
        MobyForm *form = &g_gcs->form[0];
        int i;
        LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&D_L24_003A4A78.material, 0xFFFFFFFF, 0xFFFFFFFF, 0);
        LWMODEL_MaterialReset__FP16LWMODEL_Material(&D_L24_003A4A78.material);
        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(D_L24_003A4A78.model, form->geom);
        LWMODEL_IsAnimated__FP10ApeGeomDef(form->geom);
        LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(D_L24_003A4A78.model, D_L24_003A4A78.anim, form);
        for (i = 0; i < 1; i++) {
            const AnimStateInfo *info = &D_L24_0025BB90[i];
            LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(&D_L24_003A4FA0[i], D_L24_003A4A78.anim, info, 1);
        }
        LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(D_L24_003A4A78.table, D_L24_003A4FA0, 1);
    }
    {
        MobyForm *form = &g_gcs->form[1];
        void *geom = form->geom;
        PartList *list = form->data->list;
        unsigned int i;

        for (i = 0; i < 12; i++)
            GCSFRAG_CreateTroupeFromPart__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefPC8MGD_Part(&D_L24_003A4A78.frag[i], &material, D_L24_0025BC40, geom, &list->parts[i]);
    }
    GCSMEGAROCK_Reset__Fv();
}
