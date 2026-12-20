/* ThermOpticGlasses_IsActive__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the active player is in the state that uses the first-person
 * view and, if so, whether the first-person camera is currently active.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_160F10.c.
 */

extern char *g_pActivePlayer;
extern int FIRSTPERSON_IsActive__FP6PLAYER(char *player);

long long ThermOpticGlasses_IsActive__Fv(void)
{
    long long r;
    int t;
    char *p;

    r = 0;
    p = g_pActivePlayer;
    if (*(int *)(p + 0x344) == 0x19) {
        t = FIRSTPERSON_IsActive__FP6PLAYER(p) != 0;
        r = t;
    }
    return r;
}
