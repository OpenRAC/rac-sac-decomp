/* GetDesiredState__18JackHenchbotLaunch -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the next desired state of the Jack henchbot launch: once the
 * launch animation is in its final state and has finished, the record's
 * sub-state block is returned, otherwise the state machine itself.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_16_0383B8.c.
 */

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const void *moby, int check_loop);

void *GetDesiredState__18JackHenchbotLaunch(void *self)
{
    char *moby = *(char **)(*(char **)((char *)self + 0x4) + 0x10);
    char *rec = *(char **)(moby + 0x58);

    if (*(int *)(rec + 0x120) == 0x12) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) != 0)
            return rec + 0x5C;
    }
    return self;
}
