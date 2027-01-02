/* ShardGun_PostAnimCallback__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts the shard gun's release timer down by one frame and releases the
 * shot when it runs out.
 */

typedef struct ShardGunState {
    char pad_00[0xC];
    float releaseTime; /* 0x0C */
} ShardGunState;

typedef struct Moby {
    char pad_00[0x58];
    ShardGunState *state; /* 0x58 */
} Moby;

extern void ShardGun_ReleaseFire__FP4Moby(Moby *self);

void ShardGun_PostAnimCallback__FP4Moby(Moby *self)
{
    ShardGunState *state = self->state;

    if (state->releaseTime > 0.0f) {
        state->releaseTime -= 1.0f / 25.0f;
        if (state->releaseTime <= 0.0f) {
            ShardGun_ReleaseFire__FP4Moby(self);
            state->releaseTime = 0.0f;
        }
    }
}
