/* NunBus_InitType__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the nun bus jet effect configuration and then refreshes it.
 *
 * Adapted from rac-sac-decomp src/levels/20_gadgebot/GadgetBotHelm_UpdateType__FP8MobyType.c
 * (frame and call shape); effect calls from src/levels/shared/GCSBOMBER_Init__Fv.c.
 */

extern char D_L23_003405F0[];

void JET_EffectRegister__FP16JET_EffectConfig(void *cfg);
void JET_EffectRefreshConfig__FP16JET_EffectConfig(void *cfg);

void NunBus_InitType__FP8MobyType(void *type)
{
    JET_EffectRegister__FP16JET_EffectConfig(D_L23_003405F0);
    JET_EffectRefreshConfig__FP16JET_EffectConfig(D_L23_003405F0);
}
