/* __insertion_sort__H2ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X11_v -- 188 bytes.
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

typedef struct BackgroundPersonActor BackgroundPersonActor;
typedef int (*BackgroundPersonCompare)(BackgroundPersonActor *, BackgroundPersonActor *);

extern void *memmove(void *destination, const void *source, unsigned int size);
extern void __unguarded_linear_insert__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X21_v(BackgroundPersonActor **slot, BackgroundPersonActor *value, BackgroundPersonCompare comp);

void __insertion_sort__H2ZPP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X01X11_v(BackgroundPersonActor **first, BackgroundPersonActor **last, BackgroundPersonCompare comp)
{
    BackgroundPersonActor **slot;
    BackgroundPersonActor **next;

    if (first == last) {
        return;
    }
    slot = first + 1;
    if (slot == last) {
        return;
    }
    for (;;) {
        BackgroundPersonActor *value = *slot;
        if (comp(value, *first)) {
            int count = slot - first;
            slot++;
            memmove(slot - count, first, count * 4);
            *first = value;
            next = slot;
        } else {
            __unguarded_linear_insert__H3ZPP21BackgroundPersonActorZP21BackgroundPersonActorZPFP21BackgroundPersonActorP21BackgroundPersonActor_b_X01X11X21_v(slot, value, comp);
            next = slot + 1;
        }
        slot = next;
        if (slot == last) {
            break;
        }
    }
}
