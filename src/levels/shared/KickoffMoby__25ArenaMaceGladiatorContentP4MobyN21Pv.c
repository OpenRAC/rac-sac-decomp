/* KickoffMoby__25ArenaMaceGladiatorContentP4MobyN21Pv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the kick-off to the mace gladiator content's own handler.
 *
 * Adapted from src/levels/shared/KickoffMoby__21ArenaSpiderBotContentP4MobyN21Pv.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

extern unsigned int ArenaMaceGladiator_KickoffMoby__FP4MobyN20Pv(unsigned long long, unsigned long long, unsigned long long, unsigned long long);

unsigned int KickoffMoby__25ArenaMaceGladiatorContentP4MobyN21Pv(unsigned long long argument1, unsigned long long argument2, unsigned long long argument3, unsigned long long argument4, unsigned long long argument5)
{
    return ArenaMaceGladiator_KickoffMoby__FP4MobyN20Pv(argument2, argument3, argument4, argument5);
}
