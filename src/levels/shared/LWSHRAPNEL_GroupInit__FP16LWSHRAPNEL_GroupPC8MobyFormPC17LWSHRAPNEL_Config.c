/* LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates one shrapnel form per piece of the moby's shrapnel table, builds
 * each of them and creates the group's troupe from the whole list.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/CORE/Lightweight/LW_Shrapnel/LEVEL_08_03BC20.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct LWMODEL_Material {
    int unk_00[4];
} LWMODEL_Material;

typedef struct LWSHRAPNEL_Form {
    char pad_00[0x34];
} LWSHRAPNEL_Form;

typedef struct ShrapnelPiece {
    VEC3 center;    /* 0x00 */
    float scale;    /* 0x0C */
    char pad_10[8]; /* 0x10 */
} ShrapnelPiece;

typedef struct ShrapnelTable {
    ShrapnelPiece *pieces; /* 0x00 */
    int count;             /* 0x04 */
    VEC3 origin;           /* 0x08 */
} ShrapnelTable;

typedef struct ShrapnelInfo {
    int unk_00;
    ShrapnelTable *table; /* 0x04 */
} ShrapnelInfo;

typedef struct MobyForm {
    int unk_00;
    void *geom;             /* 0x04 */
    char pad_08[0x10];
    ShrapnelInfo *shrapnel; /* 0x18 */
} MobyForm;

extern char G_lwshrapnel_defaultVTable[];

extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(LWMODEL_Material *mat, unsigned int a, unsigned int b, int c);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void LWSHRAPNEL_CreateForm__FP15LWSHRAPNEL_FormPC16LWMODEL_MaterialPC10ApeGeomDefifPC4VEC3T5(
    LWSHRAPNEL_Form *form, LWMODEL_Material *mat, void *geom, int index, float scale, VEC3 *center, VEC3 *origin);
extern void LWSHRAPNEL_CreateTroupe__FP17LWSHRAPNEL_TroupePC17LWSHRAPNEL_ConfigPC15LWSHRAPNEL_FormiPC17LWSHRAPNEL_VTable(
    void *troupe, void *config, LWSHRAPNEL_Form *forms, int count, char *vtable);

static __inline__ void *AllocOrNull(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, MobyForm *form, void *config)
{
    LWMODEL_Material mat;
    void *geom = form->geom;
    ShrapnelTable *table = form->shrapnel->table;
    int count = table->count;
    LWSHRAPNEL_Form *forms;
    int i;

    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&mat, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    forms = (LWSHRAPNEL_Form *)AllocOrNull(count * sizeof(LWSHRAPNEL_Form));
    for (i = 0; i != count; i++) {
        ShrapnelPiece *piece = &table->pieces[i];
        LWSHRAPNEL_Form *piece_form = &forms[i];

        LWSHRAPNEL_CreateForm__FP15LWSHRAPNEL_FormPC16LWMODEL_MaterialPC10ApeGeomDefifPC4VEC3T5(
            piece_form, &mat, geom, i, piece->scale, &piece->center, &table->origin);
    }
    LWSHRAPNEL_CreateTroupe__FP17LWSHRAPNEL_TroupePC17LWSHRAPNEL_ConfigPC15LWSHRAPNEL_FormiPC17LWSHRAPNEL_VTable(
        group, config, forms, count, G_lwshrapnel_defaultVTable);
}
