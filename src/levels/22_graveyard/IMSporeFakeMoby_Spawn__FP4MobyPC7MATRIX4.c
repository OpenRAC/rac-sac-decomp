/* IMSporeFakeMoby_Spawn__FP4MobyPC7MATRIX4 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the spore fake moby at the given matrix and, when the moby was
 * created, records the owning moby in its sub-record.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaLizardThugHomingbeacon_Spawn__FP7MATRIX4P4Moby_L03.c.
 */

extern void *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int a, unsigned int b, const void *matrix, unsigned char flags);

void *IMSporeFakeMoby_Spawn__FP4MobyPC7MATRIX4(void *owner, const void *matrix)
{
    void *moby;

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x43340203, 0x43340203, matrix, 0);
    if (moby != 0) {
        *(void **)(*(char **)((char *)moby + 0x58) + 0x20) = owner;
    }
    return moby;
}
