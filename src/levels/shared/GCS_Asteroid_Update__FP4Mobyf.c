/* GCS_Asteroid_Update__FP4Mobyf -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deactivates the asteroid moby and sets its initialization flags.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCS_Models_Init__FP4Moby.c.
 */

struct Moby {
    unsigned char prefix[0x64];
    unsigned int flags;
};

extern void MOBY_SetActive__FP4Mobyb(struct Moby *object, int active);

void GCS_Asteroid_Update__FP4Mobyf(struct Moby *object, float unused)
{
    MOBY_SetActive__FP4Mobyb(object, 0);
    object->flags |= 0x830;
}
