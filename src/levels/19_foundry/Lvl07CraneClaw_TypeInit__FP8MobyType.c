/* Lvl07CraneClaw_TypeInit__FP8MobyType -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes a shared shrapnel configuration block and initialises the
 * shrapnel group for the type's form.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_15F590.c.
 */

struct MobyType {
    char pad_00[4];
    void *form;               /* 0x04 */
};

extern char D_L19_00278628[];
extern char D_L19_003C0E58[];
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *cfg);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, void *form, void *cfg);

void Lvl07CraneClaw_TypeInit__FP8MobyType(struct MobyType *type)
{
    char *cfg = D_L19_00278628;

    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(cfg);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(D_L19_003C0E58, type->form, cfg);
}
