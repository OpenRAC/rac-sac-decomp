/* GooShrapnel_InitType__FP8MobyType -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the shrapnel's moby type and sets up one shrapnel group for each
 * of its forms that has a mesh to break apart.
 */

typedef struct ShrapnelMesh {
    char pad_00[0x4];
    int numPieces;                      /* 0x04 */
} ShrapnelMesh;

typedef struct MobyForm {
    char pad_00[0x4];
    int flags;                          /* 0x04 */
    char pad_08[0x10];
    ShrapnelMesh *mesh;                 /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                    /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;             /* 0x48 */
} MobyType;

typedef struct ShrapnelGroup {
    char pad_00[0x24];
    const void *emitter;                /* 0x24 */
    char pad_28[0xC];
} ShrapnelGroup;

typedef struct GooShrapnelConfig {
    int unk_00;
    void *shrapnel;                     /* 0x04 */
    unsigned char smoke;                /* 0x08 */
} GooShrapnelConfig;

extern MobyType *D_L27_0020BDFC;
extern char D_L27_0020BE00[];
extern ShrapnelGroup D_L27_00342598[];
extern GooShrapnelConfig *D_L27_00342668[];
extern GooShrapnelConfig D_L27_002431D8;
extern char D_L27_00243188[];

extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, const void *form, const void *config);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *config);

/* Reads the shrapnel settings of a configuration. */
#define GET_SHRAPNEL(out, config) do { (out) = (config)->shrapnel; } while (0)

void GooShrapnel_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;

    D_L27_0020BDFC = type;
    for (i = 0; i < type->numForms; i++) {
        MobyForm *form = &type->forms[i];

        if (form != 0 && form->flags != 0 && form->mesh != 0 && form->mesh->numPieces != 0) {
            ShrapnelGroup *group = &D_L27_00342598[i];
            void *shrapnel;

            D_L27_00342668[i] = &D_L27_002431D8;
            GET_SHRAPNEL(shrapnel, D_L27_00342668[i]);
            LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(group, form, shrapnel);
            D_L27_00342598[i].emitter = D_L27_00243188;
        }
    }
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L27_0020BE00);
}
