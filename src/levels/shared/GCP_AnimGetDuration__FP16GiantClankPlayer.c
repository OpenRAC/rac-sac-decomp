/* GCP_AnimGetDuration__FP16GiantClankPlayer -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the duration of the player's current animation, or 0 when no
 * animation is set.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1731B0.c.
 */

extern float GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(char *self, int anim);

float GCP_AnimGetDuration__FP16GiantClankPlayer(char *self)
{
    int anim = *(int *)(self + 0xBBC);

    if (anim == -1)
        return 0.0f;
    return GCP_AnimGetDuration__FP16GiantClankPlayer10GCP_AnimID(self, anim);
}
