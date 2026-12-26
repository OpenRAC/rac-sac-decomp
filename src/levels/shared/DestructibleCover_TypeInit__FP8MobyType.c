/* DestructibleCover_TypeInit__FP8MobyType -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shrapnel of the destructible covers: for each form that has
 * settings, refreshes its shrapnel configuration and sets its group up.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int modelId;           /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char formCount;        /* 0x48 */
} MobyType;

typedef struct LWSHRAPNEL_Config LWSHRAPNEL_Config;
typedef struct LWSHRAPNEL_Group LWSHRAPNEL_Group;

typedef struct CoverConfig {
    unsigned int modelId;           /* 0x00 */
    char pad_04[8];
    LWSHRAPNEL_Config *shrapnel;    /* 0x0C */
    char pad_10[0x3C];
} CoverConfig;

extern const CoverConfig D_L03_002D6E10[2];
extern LWSHRAPNEL_Group D_L03_003DCDA8;
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(LWSHRAPNEL_Config *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(LWSHRAPNEL_Group *group, const MobyForm *form, const LWSHRAPNEL_Config *config);

void DestructibleCover_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int i;
    unsigned int j;
    unsigned int count = sizeof(D_L03_002D6E10) / sizeof(D_L03_002D6E10[0]);

    for (i = 0; i < type->formCount; i++) {
        for (j = 0; j < count; j++) {
            if (type->forms[i].modelId == D_L03_002D6E10[j].modelId) {
                LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L03_002D6E10[j].shrapnel);
                LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(&D_L03_003DCDA8, &type->forms[i], D_L03_002D6E10[j].shrapnel);
            }
        }
    }
}
