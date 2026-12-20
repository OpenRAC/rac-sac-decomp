/* Lvl04BarrelHolder_TypeInit__FP8MobyType -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the shrapnel configuration and initialises its group for the
 * moby type's form.
 */

struct MobyType {
    char pad_00[4];
    const void *form;               /* 0x04 */
};

extern char D_L10_0026E490[];
extern char D_L10_003B60B0[];
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, const void *form, const void *config);

void Lvl04BarrelHolder_TypeInit__FP8MobyType(struct MobyType *type)
{
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L10_0026E490);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(D_L10_003B60B0, type->form, D_L10_0026E490);
}
