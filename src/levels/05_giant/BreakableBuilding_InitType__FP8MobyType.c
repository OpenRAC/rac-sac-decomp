/* BreakableBuilding_InitType__FP8MobyType -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shrapnel groups of every building form that has debris pieces and registers the firecracker effect.
 */

typedef struct ShrapnelMesh {
    int unk_00;
    int numPieces; /* 0x04 */
} ShrapnelMesh;

typedef struct MobyForm {
    int unk_00;
    int flags;          /* 0x04 */
    char pad_08[0x10];
    ShrapnelMesh *mesh; /* 0x18 */
    char pad_1C[0x18];
} MobyForm; /* 0x34 */

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;        /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms; /* 0x48 */
} MobyType;

typedef struct { char data[0x34]; } LWSHRAPNEL_Group;
typedef struct { int unk_00[16]; } LWSHRAPNEL_Config;

extern LWSHRAPNEL_Config D_L05_002030B0;
extern LWSHRAPNEL_Group D_L05_003371B8[];

extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, const void *form, const void *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

void BreakableBuilding_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;

    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L05_002030B0);
    for (i = 0; i < type->numForms; i++) {
        MobyForm *form = &type->forms[i];

        if (form && form->flags && form->mesh && form->mesh->numPieces) {
            LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(&D_L05_003371B8[i], form, &D_L05_002030B0);
        }
    }
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x19);
}
