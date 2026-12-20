/* __insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Insertion sort over an array of background person actor pointers, using
 * a caller-supplied comparison; each element before the first is inserted
 * at the front or by an unguarded linear insert.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_037270.c.
 */

typedef struct BackgroundPersonSimpleActor BackgroundPersonSimpleActor;
typedef int (*BackgroundPersonCompare)(BackgroundPersonSimpleActor *, BackgroundPersonSimpleActor *);

extern void *memmove(void *destination, const void *source, unsigned int size);
extern void __unguarded_linear_insert__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X21_v(BackgroundPersonSimpleActor **slot, BackgroundPersonSimpleActor *value, BackgroundPersonCompare comp);

void __insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **last, BackgroundPersonCompare comp)
{
    BackgroundPersonSimpleActor **slot;
    BackgroundPersonSimpleActor **next;

    if (first == last) {
        return;
    }
    slot = first + 1;
    if (slot == last) {
        return;
    }
    for (;;) {
        BackgroundPersonSimpleActor *value = *slot;
        if (comp(value, *first)) {
            int count = slot - first;
            slot++;
            memmove(slot - count, first, count * 4);
            *first = value;
            next = slot;
        } else {
            __unguarded_linear_insert__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X11X21_v(slot, value, comp);
            next = slot + 1;
        }
        slot = next;
        if (slot == last) {
            break;
        }
    }
}
