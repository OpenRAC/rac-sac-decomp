/* AnimeWoosh_BackupDrawMobys__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Saves the four draw moby entries of the anime woosh.
 */

typedef struct Moby Moby;

extern Moby *D_L07_003A0830[4]; /* mobys being drawn */
extern Moby *D_L07_003A0840[4]; /* saved copy */

void AnimeWoosh_BackupDrawMobys__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        D_L07_003A0840[i] = D_L07_003A0830[i];
    }
}
