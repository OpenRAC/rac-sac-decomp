/* Arena4_EnemyIsToweled__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 0 for the two enemy classes that are never towelled; otherwise
 * returns the mesh group visibility of group 1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SnowmobileMine_Ignore__FP4Mobyb.c.
 */

struct Moby;

struct MobyClassHolder {
    unsigned char pad_00[0x30];
    unsigned int class_id;              /* 0x30 */
};

struct Moby {
    unsigned char pad_00[0x40];
    struct MobyClassHolder *holder;     /* 0x40 */
};

extern int MOBY_GetMeshGroupVisibility__FPC4MobyUc(const struct Moby *moby, unsigned char group);

int Arena4_EnemyIsToweled__FP4Moby(struct Moby *self)
{
    unsigned int class_id = self->holder->class_id;
    int result;

    if (class_id == 0xE58DCD01)
        result = 0;
    else if (class_id == 0xF1B2B8B2)
        result = 0;
    else
        result = MOBY_GetMeshGroupVisibility__FPC4MobyUc(self, 1);
    return result;
}
