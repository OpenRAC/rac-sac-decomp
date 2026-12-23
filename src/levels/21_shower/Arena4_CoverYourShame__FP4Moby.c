/* Arena4_CoverYourShame__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lowers a counter by one and returns 1 once three snapshots are taken; before that it sets
 * a flag and returns 0.
 */

struct Moby;

extern int D_L21_0028D1A4;
extern unsigned int D_L21_0028D1A8;         /* the number of snapshots taken */
extern unsigned char D_L21_0028D1AC;

int Arena4_CoverYourShame__FP4Moby(struct Moby *enemy)
{
    if (D_L21_0028D1A4 != 0)
        D_L21_0028D1A4--;
    if (D_L21_0028D1A8 < 3) {
        D_L21_0028D1AC = 1;
        return 0;
    }
    return 1;
}
