/* Lvl05CardGameController_Flame__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the object on fire with the card game's flame settings.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;
typedef struct VEC3 VEC3;

extern const char D_L15_00298B80[];
extern const char G_mobyFlameDefaultEffect[];

extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const MobyFlameConfig *config, float damage, unsigned int flags, PLAYER *player, int strength,
    unsigned char flag, const MobyFlameEffect *effect, const VEC3 *offset);

void Lvl05CardGameController_Flame__FP4Moby(Moby *moby)
{
    MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
        moby, (const MobyFlameConfig *)D_L15_00298B80, 0.0f, 0, 0, 0, 1,
        (const MobyFlameEffect *)G_mobyFlameDefaultEffect, 0);
}
