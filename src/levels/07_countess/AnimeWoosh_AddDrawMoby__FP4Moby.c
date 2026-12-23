/* AnimeWoosh_AddDrawMoby__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a moby to the list drawn during the woosh effect and looks for the
 * next free entry.
 */

typedef struct Moby Moby;

extern Moby *D_L07_003A0830[4];     /* mobies to draw */
extern unsigned int D_L07_0025C554; /* next free entry */
extern unsigned int D_L07_0025C558; /* number of entries in use */

static __inline__ void FindNextFree(void)
{
    unsigned int i;

    for (i = D_L07_0025C554 + 1; i < 4; i++) {
        if (D_L07_003A0830[i] == 0) {
            D_L07_0025C554 = i;
            return;
        }
    }
}

void AnimeWoosh_AddDrawMoby__FP4Moby(Moby *moby)
{
    if (D_L07_0025C558 < 4) {
        D_L07_003A0830[D_L07_0025C554] = moby;
        D_L07_0025C558++;
        FindNextFree();
    }
}
