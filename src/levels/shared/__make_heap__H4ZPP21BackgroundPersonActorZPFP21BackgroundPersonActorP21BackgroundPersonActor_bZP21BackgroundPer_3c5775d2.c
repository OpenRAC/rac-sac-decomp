/* __make_heap__H4ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_bZP21BackgroundPersonActorZi_X01X01X11PX21PX31_v -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a max heap over a pointer array by sifting down from the middle.
 * Adapted from rac-sac-decomp src/levels/shared/__make_heap__H3ZPUsZUsZi_X01X01PX11PX21_v.c.
 */

struct BackgroundPersonActor;
typedef int (*BackgroundPersonCompare)(struct BackgroundPersonActor *, struct BackgroundPersonActor *);

extern void __adjust_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(struct BackgroundPersonActor **heap, int hole, int count, struct BackgroundPersonActor *value, BackgroundPersonCompare comp);

void __make_heap__H4ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_bZP21BackgroundPersonActorZi_X01X01X11PX21PX31_v(struct BackgroundPersonActor **base, struct BackgroundPersonActor **end, BackgroundPersonCompare comp, struct BackgroundPersonActor **vt, int *dt)
{
    int count = end - base;
    int index;

    if (count < 2) {
        return;
    }
    index = (count - 2) / 2;
    while (1) {
        __adjust_heap__H4ZPP21BackgroundPersonActorZiZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X11X21X31_v(base, index, count, base[index], comp);
        if (index == 0) {
            return;
        }
        index--;
    }
}
