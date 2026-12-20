/* GCSMAXI_Init__Fv -- 412 bytes. LEVEL24.REL 0x0D24C0 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xFC; 6 of 103 words differ.
 * Up to the state-creation loop it matches. In that loop retail advances
 * the two induction pointers in the opposite order, and later in the
 * fragment loop two saved registers (end pointer and the material-offset
 * pointer) are swapped, which also changes the loop compare. Class:
 * register allocation and scheduling.
 *
 * Initialises the maxi troupe: registers its effect, creates the troupe,
 * its material, model file, animation file, states and table, creates
 * fragment troupes per slot, then resets it.
 *
 * Reopen with typed struct arrays for the state and info tables and indexed
 * access in both loops, or with the loop-invariant addresses declared in
 * the other order, to flip the saved-register assignment.
 */
extern char D_L24_0035AF28[];
extern char D_L24_0025BB68[];
extern char D_L24_003A4870[];
extern char D_L24_003A48A4[];
extern char D_L24_003A48AC[];
extern char D_L24_003A4A58[];
extern char D_L24_0025B860[];
extern char D_L24_0025B8A8[];
extern char *g_gcs;

extern void JET_EffectRegister__FP16JET_EffectConfig(char *a0);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(char *t, char *type);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(char *m, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(char *m);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(char *f, char *g);
extern void LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(char *mf, char *af, char *form);
extern void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(char *s, char *f, char *info, int n);
extern void LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(char *t, char *s, int n);
extern void GCSFRAG_CreateTroupeFromForm__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC8MobyForm(char *t, char *m, char *c, char *form);
extern void GCSMAXI_Reset__Fv(void);

void GCSMAXI_Init__Fv(void)
{
    char mat[4];
    char *form;
    char *p;
    char *end;
    char *mp;
    int i;
    int off;

    JET_EffectRegister__FP16JET_EffectConfig(D_L24_0035AF28);
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L24_003A4870, D_L24_0025BB68);
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(mat, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(mat);
    form = g_gcs + 0xD0;
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(D_L24_003A4870 + 0x1C, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(D_L24_003A4870 + 0x1C);
    LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(D_L24_003A4870 + 0x20, *(char **)(form + 4));
    LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(D_L24_003A4870 + 0x20, D_L24_003A4870 + 0x34, form);
    for (i = 0; i < 1; i++) {
        LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(D_L24_003A4A58 + i * 0x1C, D_L24_003A48A4, D_L24_0025B860 + i * 0x10, 1);
    }
    LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(D_L24_003A48AC, D_L24_003A4A58, 1);
    p = D_L24_003A48AC + 8;
    mp = p;
    end = D_L24_003A48AC + 0x1A8;
    off = 0x104;
    do {
        GCSFRAG_CreateTroupeFromForm__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC8MobyForm(p, mp - 0x28, D_L24_0025B8A8, g_gcs + off);
        p += 0x68;
        off += 0x34;
    } while (p < end);
    GCSMAXI_Reset__Fv();
}
