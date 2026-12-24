/* ShrapnelMoby_InitType__FP8MobyType -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the shrapnel settings of every form of the object type by the form's
 * identifier, prepares its group of pieces and refreshes the three settings.
 * The retail code also tests the address of each form for null, which cannot
 * fail for an element of the array; the test is kept.
 */

typedef struct LWSHRAPNEL_Config LWSHRAPNEL_Config;

typedef struct FormModel {
    int unk_00;                     /* 0x00 */
    int numPieces;                  /* 0x04 */
} FormModel;

typedef struct MobyForm {
    char pad_00[0x18];
    FormModel *model;               /* 0x18 */
    char pad_1C[4];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x34];
} LWSHRAPNEL_Group;

typedef struct ShrapnelKind {
    unsigned int id;                /* 0x00 */
    LWSHRAPNEL_Config *config;      /* 0x04 */
    unsigned char smoke;            /* 0x08 */
} ShrapnelKind;

extern MobyType *D_L01_0026C7D0;
extern LWSHRAPNEL_Group D_L01_003B26D8[];
extern ShrapnelKind *D_L01_003B2878[];
extern ShrapnelKind D_L01_002ADC88[6];
extern LWSHRAPNEL_Config D_L01_0026C7D8;
extern LWSHRAPNEL_Config D_L01_0026C858;
extern LWSHRAPNEL_Config D_L01_0026C8D8;

extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
    LWSHRAPNEL_Group *group, const MobyForm *form, const LWSHRAPNEL_Config *config);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(LWSHRAPNEL_Config *config);

void ShrapnelMoby_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;
    unsigned int j;

    D_L01_0026C7D0 = type;
    for (i = 0; i < type->numForms; i++) {
        MobyForm *form = &type->forms[i];

        if (form != 0 && form->model != 0 && form->model->numPieces != 0) {
            D_L01_003B2878[i] = &D_L01_002ADC88[0];
            for (j = 1; j < 6; j++) {
                if (form->id == D_L01_002ADC88[j].id) {
                    D_L01_003B2878[i] = &D_L01_002ADC88[j];
                    break;
                }
            }
            LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
                &D_L01_003B26D8[i], form, D_L01_003B2878[i]->config);
        }
    }
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L01_0026C7D8);
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L01_0026C858);
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L01_0026C8D8);
}
