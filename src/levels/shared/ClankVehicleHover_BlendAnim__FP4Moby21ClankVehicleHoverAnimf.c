/* ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the requested hover animation in the vehicle state and blends the
 * moby into that animation.
 */

struct Moby;

extern int MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int loop, int unused, float zero);

typedef struct ClankVehicleHoverState {
    char pad_00[0xF4];
    unsigned int anim;      /* 0xF4 */
} ClankVehicleHoverState;

typedef struct Moby {
    char pad_00[0x58];
    ClankVehicleHoverState *state;  /* 0x58 */
} Moby;

int ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(Moby *self, unsigned int anim, float blend)
{
    ClankVehicleHoverState *state = self->state;

    state->anim = anim;
    return MOBY_BlendMobyAnim__FP4MobyUifbT3f((struct Moby *)self, anim, blend, 0, 1, 0.0f);
}
