/* AnimeWoosh_RestoreDrawMobys__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the four saved draw moby entries of the anime woosh back.
 */

typedef struct Moby Moby;

extern Moby *D_L07_003A0830[4]; /* mobys being drawn */
extern Moby *D_L07_003A0840[4]; /* saved copy */

void AnimeWoosh_RestoreDrawMobys__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        D_L07_003A0830[i] = D_L07_003A0840[i];
    }
}
