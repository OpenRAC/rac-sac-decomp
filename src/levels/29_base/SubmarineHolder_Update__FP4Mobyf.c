/* SubmarineHolder_Update__FP4Mobyf -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the holder for good once its submarine is gone.
 */

typedef struct SubmarineHolderParams {
    struct Moby *submarine;             /* 0x00 */
} SubmarineHolderParams;

typedef struct Moby {
    char pad_00[0x54];
    SubmarineHolderParams *params;      /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;                 /* 0x64 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

void SubmarineHolder_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    if (!(self->params->submarine->flags & 1)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
}
