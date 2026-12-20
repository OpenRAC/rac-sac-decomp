/* PowerupHealthVehicle_CheckPlayerStatus__FP4MobyP6PLAYER -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when PLAYER_CanHeal accepts the second object and the squared distance
 * between the first object and the player object is below nine, otherwise 0.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PowerupHealth_CheckPlayerStatus__FP4MobyP6PLAYER.c.
 */

extern int PLAYER_CanHeal__FP6PLAYER(char *a0);
extern char *g_cvPMoby;

int PowerupHealthVehicle_CheckPlayerStatus__FP4MobyP6PLAYER(char *a0, char *a1)
{
    float *pa;
    float *pb;
    float dx;
    float dy;
    float dz;
    int r;

    r = 0;
    if (PLAYER_CanHeal__FP6PLAYER(a1) != 0) {
        pa = (float *)(a0 + 0x30);
        pb = (float *)(g_cvPMoby + 0x30);
        dx = pb[0] - pa[0];
        dy = pb[1] - pa[1];
        dz = pb[2] - pa[2];
        if (dx * dx + dy * dy + dz * dz < 9.0f) {
            r = 1;
        }
    }
    return r;
}
