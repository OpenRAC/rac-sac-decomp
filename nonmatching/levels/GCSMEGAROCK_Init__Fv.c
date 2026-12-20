/* GCSMEGAROCK_Init__Fv -- 436 bytes. LEVEL24.REL 0x0D6008 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x116; 2 of 109 words differ.
 * Retail builds the high half of the table address directly in the saved
 * register that holds it, while the attempt builds it in a scratch
 * register, and the following add writes the saved register from that
 * scratch value. Class: register allocation.
 *
 * Registers the effect, creates the troupe with its model and animation
 * files, state and table, builds a fragment troupe for each part of the
 * model, then resets the troupe.
 *
 * Reopen with the table pointer assigned after the table-create call or
 * passed directly as the argument, or with the symbol declared as a typed
 * array, so the address is formed in place in the saved register.
 */
typedef struct {
    int w_00;
    void *geom_04;              /* 0x04 */
} Form;

typedef struct {
    char *base_00;              /* 0x00 */
} PartTable;

typedef struct {
    char pad_00[4];
    PartTable *table_04;        /* 0x04 */
} PartList;

typedef struct {
    char pad_00[4];
    void *geom_04;              /* 0x04 */
    char pad_08[0x10];
    PartList *list_18;          /* 0x18 */
} Model;

typedef struct {
    char pad_00[0x514];
    Model model_514;            /* 0x514 */
} Gcs;

extern Gcs *g_gcs;
extern char D_L24_0035B7B8[];
extern char D_L24_003A4A78[];
extern char D_L24_003A4AAC[];
extern char D_L24_003A4AB4[];
typedef struct { char b[0x1C]; } State;
typedef struct { char b[0x10]; } StateInfo;

extern State D_L24_003A4FA0[];
extern char D_L24_0025C070[];
extern StateInfo D_L24_0025BB90[];
extern char D_L24_0025BC40[];

extern void JET_EffectRegister__FP16JET_EffectConfig(char *cfg);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(char *troupe, char *type);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(char *m, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(char *m);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(char *f, void *geom);
extern int LWMODEL_IsAnimated__FP10ApeGeomDef(void *geom);
extern void LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(char *f, char *a, Form *form);
extern void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(State *s, char *f, StateInfo *info, int n);
extern void LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(char *t, State *states, int n);
extern void GCSFRAG_CreateTroupeFromPart__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefPC8MGD_Part(char *t, char *m, char *cfg, void *geom, char *part);
extern void GCSMEGAROCK_Reset__Fv(void);

void GCSMEGAROCK_Init__Fv(void)
{
    char mat[16];
    char *troupe;
    char *p;
    char *end;
    Form *form;
    Model *model;
    void *geom;
    PartTable *table;
    int i;
    int k;

    JET_EffectRegister__FP16JET_EffectConfig(D_L24_0035B7B8);
    troupe = D_L24_003A4A78;
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L24_0025C070);
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(mat, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(mat);
    form = (Form *)((char *)g_gcs + 0x4E0);
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(troupe + 0x1C, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(troupe + 0x1C);
    LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(troupe + 0x20, form->geom_04);
    LWMODEL_IsAnimated__FP10ApeGeomDef(form->geom_04);
    LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(troupe + 0x20, troupe + 0x34, form);
    for (i = 0; i < 1; i++) {
        StateInfo *info = &D_L24_0025BB90[i];
        State *s = &D_L24_003A4FA0[i];

        LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(s, D_L24_003A4AAC, info, 1);
    }
    p = D_L24_003A4AB4;
    LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(p, D_L24_003A4FA0, 1);
    end = p + 0x4E8;
    k = 0;
    model = &g_gcs->model_514;
    geom = model->geom_04;
    table = model->list_18->table_04;
    p += 8;
    do {
        GCSFRAG_CreateTroupeFromPart__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefPC8MGD_Part(p, mat, D_L24_0025BC40, geom, table->base_00 + k);
        p += 0x68;
        k += 0x18;
    } while (p < end);
    GCSMEGAROCK_Reset__Fv();
}
