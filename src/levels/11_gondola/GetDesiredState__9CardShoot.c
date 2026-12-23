/* GetDesiredState__9CardShoot -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the desired state for the card shooter: while the owner's state
 * at 0x124 is 0xF and the secondary hit has ended, it yields the owner's
 * sub-block at 0xA8; otherwise it yields the shooter itself.
 */

extern int ANIM_SecondaryHitEnd__FP4Moby(void *moby);

void *GetDesiredState__9CardShoot(void *self)
{
    char *moby = *(char **)(*(char **)((char *)self + 0x4) + 0x10);
    char *rec = *(char **)(moby + 0x58);

    if (*(int *)(rec + 0x124) == 0xF) {
        if (ANIM_SecondaryHitEnd__FP4Moby(moby) != 0)
            return rec + 0xA8;
    }
    return self;
}
