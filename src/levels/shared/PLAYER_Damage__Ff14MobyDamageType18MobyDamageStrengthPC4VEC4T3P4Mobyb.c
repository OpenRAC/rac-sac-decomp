/* PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies a damage hit from a moby to the active player, forwarding the
 * arguments unchanged to the full player damage routine.
 * Returns the result of that routine.
 */

extern void *g_pActivePlayer;
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(void *player, float amount, int type, int strength, const void *pos, void *param, void *moby, int flag);

int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength, const void *pos, void *param, void *moby, int flag)
{
    return PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(g_pActivePlayer, amount, type, strength, pos, param, moby, flag);
}
