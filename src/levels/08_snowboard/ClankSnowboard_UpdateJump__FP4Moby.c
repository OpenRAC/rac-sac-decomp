/* ClankSnowboard_UpdateJump__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the common vehicle jump and picks the snowboard animation: take-off when
 * the board leaves the ground, the fall after it, the ground mix after landing.
 */

struct Moby;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct SnowboardState {
    char pad_000[0x1E];
    unsigned char onGround;     /* 0x01E */
    char pad_01F[0x31];
    float fallSpeed;            /* 0x050 */
    char pad_054[0x20];
    unsigned int vehicleFlags;  /* 0x074 */
    char pad_078[0x7C];
    float speed;                /* 0x0F4 */
    char pad_0F8[0x64];
    int anim;                   /* 0x15C */
    VEC2 mix;                   /* 0x160 */
    float mixSpeed;             /* 0x168 */
    int flags;                  /* 0x16C */
    int ammo;                   /* 0x170 */
} SnowboardState;

typedef struct Moby {
    char pad_00[0x58];
    SnowboardState *state;      /* 0x58 */
} Moby;

extern void ClankVehicle_UpdateJump__FP4Moby(Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void ClankSnowboard_SnapToMixedAnim__FP4Moby(Moby *moby);
extern void ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(Moby *moby, int anim);

void ClankSnowboard_UpdateJump__FP4Moby(Moby *moby)
{
    SnowboardState *state = moby->state;
    unsigned char wasOnGround = state->onGround;

    ClankVehicle_UpdateJump__FP4Moby(moby);
    if (wasOnGround && !state->onGround) {
        ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 5);
    } else if (state->onGround) {
        if (state->anim == 7 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ClankSnowboard_SnapToMixedAnim__FP4Moby(moby);
        }
    } else if (state->anim == 5) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) || state->fallSpeed < 0.0f) {
            ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 6);
        }
    }
}
