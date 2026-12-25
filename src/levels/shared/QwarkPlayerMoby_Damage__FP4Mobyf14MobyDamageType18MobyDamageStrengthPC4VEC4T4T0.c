/* QwarkPlayerMoby_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the damage done to the player's own moby on to the player; damage to any other
 * moby of this type is ignored.
 * The result of PLAYER_Damage is dropped.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source, int force);

int QwarkPlayerMoby_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float amount, int type,
    int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    if (moby != g_pActivePlayer->moby) {
        return 1;
    }
    PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(amount, type, strength, pos, dir, source, 0);
    return 2;
}
