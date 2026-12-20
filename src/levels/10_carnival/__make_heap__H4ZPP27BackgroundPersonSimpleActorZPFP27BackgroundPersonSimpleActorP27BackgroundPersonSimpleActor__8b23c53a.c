/* __make_heap__H4ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_bZP27BackgroundPersonSimpleActorZi_X01X01X11PX21PX31_v -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a max heap over a pointer array by sifting down from the middle.
 * Adapted from rac-sac-decomp src/levels/shared/__make_heap__H3ZPUsZUsZi_X01X01PX11PX21_v.c.
 */

struct BackgroundPersonSimpleActor;

extern void __adjust_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(struct BackgroundPersonSimpleActor **heap, int hole, int count, struct BackgroundPersonSimpleActor *value, void *comp);

void __make_heap__H4ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_bZP27BackgroundPersonSimpleActorZi_X01X01X11PX21PX31_v(struct BackgroundPersonSimpleActor **base, struct BackgroundPersonSimpleActor **end, void *comp, struct BackgroundPersonSimpleActor **vt, int *dt)
{
    int count = end - base;
    int index;

    if (count < 2) {
        return;
    }
    index = (count - 2) / 2;
    while (1) {
        __adjust_heap__H4ZPP27BackgroundPersonSimpleActorZiZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X11X21X31_v(base, index, count, base[index], comp);
        if (index == 0) {
            return;
        }
        index--;
    }
}
