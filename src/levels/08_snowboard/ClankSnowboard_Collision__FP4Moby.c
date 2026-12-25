/* ClankSnowboard_Collision__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the common vehicle collision and plays the animation for leaving or
 * touching the ground; returns whether something was hit.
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

extern int ClankVehicle_Collision__FP4MobyPb(Moby *moby, unsigned char *hit);
extern void ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(Moby *moby, int anim);

int ClankSnowboard_Collision__FP4Moby(Moby *moby)
{
    unsigned char hit;
    int change = ClankVehicle_Collision__FP4MobyPb(moby, &hit);
    SnowboardState *state = moby->state;

    if (!(state->vehicleFlags & 1)) {
        if (change == 1) {
            ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 6);
        } else if (change == 2) {
            ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 7);
            state->flags |= 0x10;
        }
    }
    return hit;
}
