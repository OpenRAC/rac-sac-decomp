/* ClankPlr_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes damage dealt to the player's moby on to the player. Any other moby of
 * this type takes no damage and reports the hit as handled.
 */

typedef struct VEC4 VEC4;
typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker, int force);

int ClankPlr_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    if (moby != g_pActivePlayer->moby) {
        return 1;
    }
    return PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(amount, type, strength, pos, dir, attacker, 0);
}
