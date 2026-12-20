/* HUDHELP_IsHelpShowingWith__Fi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D7CA8.c (commit 3470a58cb).
 */

extern int HUDHELP_IsHelpShowing__Fv(void);
extern int D_L01_0025CB98;

long long HUDHELP_IsHelpShowingWith__Fi(int value)
{
    long long r;
    int t;

    r = 0;
    if (HUDHELP_IsHelpShowing__Fv() != 0) {
        t = D_L01_0025CB98 == value;
        r = t;
    }
    return r;
}
