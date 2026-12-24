/* BoltThief_Term__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a bolt thief that carries the flag 8 from coming back after a checkpoint.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

void BoltThief_Term__FP4Moby(Moby *self)
{
    if (self->flags & 8)
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
