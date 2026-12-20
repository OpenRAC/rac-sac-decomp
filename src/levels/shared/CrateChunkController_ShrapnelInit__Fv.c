/* CrateChunkController_ShrapnelInit__Fv -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the crate-chunk moby type, and for each of its geometry entries
 * whose id appears in a 14-entry id table creates the matching shrapnel form;
 * then refreshes the shrapnel config and creates the crate chunk troupe.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_15F9B0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[4];
    void *geom_04;
    char pad_08[0x18];
    int id_20;
    char pad_24[0x10];
} Geom;

typedef struct {
    char pad_00[4];
    Geom *geoms_04;
    char pad_08[0x40];
    unsigned char count_48;
} MobyType;

typedef struct {
    char pad_00[0x34];
} Form;

typedef struct {
    char head_00[0x34];
    Form forms_34[14];
} Troupe;

extern const int D_L01_002AB620[14];
extern Form D_L01_003B19F4[14];
extern Vec3 g_zeroVec3;
extern char D_L01_0026B610[];
extern Troupe g_crateChunkController;
extern char D_L01_002AB6E0[];

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(char *mat, unsigned int a, unsigned int b, int c);
extern void LWSHRAPNEL_CreateForm__FP15LWSHRAPNEL_FormPC16LWMODEL_MaterialPC10ApeGeomDefifPC4VEC3T5(Form *f, char *mat, void *geom, int a, float scale, Vec3 *p, Vec3 *q);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(char *cfg);
extern void LWSHRAPNEL_CreateTroupe__FP17LWSHRAPNEL_TroupePC17LWSHRAPNEL_ConfigPC15LWSHRAPNEL_FormiPC17LWSHRAPNEL_VTable(Troupe *t, char *cfg, Form *forms, int n, char *vt);

void CrateChunkController_ShrapnelInit__Fv(void)
{
    char mat[16];
    MobyType *type;
    Geom *it;
    Geom *end;
    int id;
    int j;

    type = MOBY_GetType__FUi(0x03EB6DAE);
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(mat, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    it = type->geoms_04;
    end = it + type->count_48;
    for (; it != end; it++) {
        id = it->id_20;
        for (j = 0; j != 14; j++) {
            if (id == D_L01_002AB620[j])
                break;
        }
        if (j != 14)
            LWSHRAPNEL_CreateForm__FP15LWSHRAPNEL_FormPC16LWMODEL_MaterialPC10ApeGeomDefifPC4VEC3T5(&D_L01_003B19F4[j], mat, it->geom_04, -1, 0.15f, &g_zeroVec3, &g_zeroVec3);
    }
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L01_0026B610);
    LWSHRAPNEL_CreateTroupe__FP17LWSHRAPNEL_TroupePC17LWSHRAPNEL_ConfigPC15LWSHRAPNEL_FormiPC17LWSHRAPNEL_VTable(&g_crateChunkController, D_L01_0026B610, g_crateChunkController.forms_34, 14, D_L01_002AB6E0);
}
