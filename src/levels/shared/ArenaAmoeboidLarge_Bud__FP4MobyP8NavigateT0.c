/* ArenaAmoeboidLarge_Bud__FP4MobyP8NavigateT0 -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Buds a medium amoeboid of the kind that a large one throws off.
 */

typedef struct Moby Moby;
typedef struct Navigate Navigate;

extern Moby *ArenaAmoeboidMedium_Bud__FP4MobyP8NavigateT0b(Moby *self, Navigate *navigate, Moby *controller, int fromLarge);

Moby *ArenaAmoeboidLarge_Bud__FP4MobyP8NavigateT0(Moby *self, Navigate *navigate, Moby *controller)
{
    return ArenaAmoeboidMedium_Bud__FP4MobyP8NavigateT0b(self, navigate, controller, 1);
}
