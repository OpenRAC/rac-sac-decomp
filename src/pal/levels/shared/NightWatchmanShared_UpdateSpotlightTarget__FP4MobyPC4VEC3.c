/* NightWatchmanShared_UpdateSpotlightTarget__FP4MobyPC4VEC3 -- 64 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Swings the direction of the watchman's spotlight towards a target with a damped spring.
 */

typedef struct VEC3 {
    float x, y, z;                          /* 0x00 */
} VEC3;

typedef struct WatchmanState {
    char pad_00[0x14];
    VEC3 spotlight;                         /* 0x14 */
    char pad_20[0x14];
    float spotlightSpeed;                   /* 0x34 */
} WatchmanState;

typedef struct Moby {
    char pad_00[0x58];
    WatchmanState *state;                   /* 0x58 */
} Moby;

extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *value, float *speed, const VEC3 *target, float step, float decay);

void NightWatchmanShared_UpdateSpotlightTarget__FP4MobyPC4VEC3(Moby *self, const VEC3 *target)
{
    WatchmanState *state = self->state;

    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&state->spotlight, &state->spotlightSpeed, target,
                                               12.0f * (1.0f / 50.0f), 0.81873077f);
}
