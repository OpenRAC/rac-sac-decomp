/* AnimeWoosh_RemoveDrawMoby__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a moby out of the list drawn during the woosh effect and clears its
 * two draw flags.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags; /* 0x64 */
} Moby;

extern Moby *D_L07_003A0830[4];     /* mobies to draw */
typedef struct {
    unsigned int value;
} Counter;

extern Counter D_L07_0025C554; /* next free entry */
extern Counter D_L07_0025C558; /* number of entries in use */

void AnimeWoosh_RemoveDrawMoby__FP4Moby(Moby *moby)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (D_L07_003A0830[i] == moby) {
            D_L07_0025C554.value = i;
            D_L07_003A0830[i] = 0;
            D_L07_0025C558.value--;
            moby->flags &= ~0x20;
            moby->flags &= ~0x40000;
            return;
        }
    }
}
