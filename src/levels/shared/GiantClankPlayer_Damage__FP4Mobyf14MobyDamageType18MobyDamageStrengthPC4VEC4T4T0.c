/* GiantClankPlayer_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes damage done to the Giant Clank moby on to its player.
 */

typedef struct PLAYER PLAYER;
typedef struct VEC4 VEC4;

typedef struct GiantClankState {
    PLAYER *player; /* 0x0 */
} GiantClankState;

typedef struct Moby {
    char pad_00[0x58];
    GiantClankState *state; /* 0x58 */
} Moby;

extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int flag);

int GiantClankPlayer_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    return PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(moby->state->player, amount, type, strength, pos, dir, source, 0);
}
