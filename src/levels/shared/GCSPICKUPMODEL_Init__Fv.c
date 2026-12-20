/* GCSPICKUPMODEL_Init__Fv -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a shared material, then for each of the two pickup-model entries
 * creates its troupe from the entry's form and registers its attention flare.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1288B8.c.
 */

typedef struct GCSPickupModelEntry {
    int idx_00;
    char row_04[0x0C];
    int flare_10;
    char pad_14[0x0C];
} GCSPickupModelEntry;

extern GCSPickupModelEntry D_L24_00226B20[2];
extern char g_gcspickupmodel[];
extern char g_AttentionGetter_flareConfig[];
extern char *g_gcs;

extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(void *mat, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(void *mat);
extern void GCSPICKUPMODEL_CreateTroupeFromForm__FP21GCSPICKUPMODEL_TroupePC16LWMODEL_MaterialPC21GCSPICKUPMODEL_ConfigPC8MobyForm(void *troupe, void *mat, void *cfg, int *form);
extern void AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(void *cfg);

void GCSPICKUPMODEL_Init__Fv(void)
{
    char mat[0x10];
    int i;
    GCSPickupModelEntry *e;
    GCSPickupModelEntry *base;
    char *troupe;
    char *row;

    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(mat, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(mat);
    base = D_L24_00226B20;
    row = base->row_04;
    e = base;
    troupe = g_gcspickupmodel;
    i = 0;
    do {
        GCSPICKUPMODEL_CreateTroupeFromForm__FP21GCSPICKUPMODEL_TroupePC16LWMODEL_MaterialPC21GCSPICKUPMODEL_ConfigPC8MobyForm(troupe, mat, row, (int *)(g_gcs + e->idx_00 * 0x34));
        row += 0x20;
        troupe += 0x3C;
        i++;
        AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(g_AttentionGetter_flareConfig + e->flare_10 * 0xA0);
        e++;
    } while (i != 2);
}
