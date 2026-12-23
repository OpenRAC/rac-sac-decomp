/* Lvl08Barricade_InitType__FP8MobyType -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the two shrapnel groups of the barricade, one for each of its forms,
 * and refreshes their shared configuration.
 */

typedef struct {
    char pad_00[0x34];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;                 /* 0x04 */
} MobyType;

typedef struct {
    char pad_00[0x38];
} LWSHRAPNEL_Group;

typedef struct {
    char pad_00[0x10];
} LWSHRAPNEL_Config;

extern LWSHRAPNEL_Config D_L23_0020C6C0;
extern LWSHRAPNEL_Group D_L23_00340CA8;
extern LWSHRAPNEL_Group D_L23_00340CE0;
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
    LWSHRAPNEL_Group *group, const MobyForm *form, const LWSHRAPNEL_Config *config);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(LWSHRAPNEL_Config *config);

void Lvl08Barricade_InitType__FP8MobyType(MobyType *type)
{
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
        &D_L23_00340CA8, &type->forms[0], &D_L23_0020C6C0);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
        &D_L23_00340CE0, &type->forms[1], &D_L23_0020C6C0);
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L23_0020C6C0);
}
