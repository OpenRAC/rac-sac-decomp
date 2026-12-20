/* PiggyMeat_TypeInit__FP8MobyType -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the flare config of the attention getter and stores the moby
 * type pointer passed in as the module's piggy meat type.
 *
 * Adapted from rac-sac-decomp src/levels/30_boss/KlunkGadetbot_InitType__FP8MobyType.c.
 */

struct MobyType;

extern void AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(void *config);
extern unsigned char g_AttentionGetter_flareConfig[];
extern struct MobyType *D_L03_00295EB0;

void PiggyMeat_TypeInit__FP8MobyType(struct MobyType *type)
{
    unsigned char *cfg = g_AttentionGetter_flareConfig;

    AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(cfg + 0xA0);
    D_L03_00295EB0 = type;
}
