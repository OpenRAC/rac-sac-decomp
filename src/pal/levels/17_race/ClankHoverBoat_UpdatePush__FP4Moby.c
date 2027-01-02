/* ClankHoverBoat_UpdatePush__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the sideways push of the hover boat die away and adds it to the velocity.
 * The original subtracts and adds back the goal of the push, which is zero.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct HoverBoat {
    char pad_00[0x44];
    VEC3 velocity;                  /* 0x44 */
    char pad_50[0x1A4];
    float pushPos;                  /* 0x1F4 */
    float pushVel;                  /* 0x1F8 */
} HoverBoat;

typedef struct Moby {
    char pad_00[0x58];
    HoverBoat *state;               /* 0x58 */
} Moby;

extern float fabsf(float x);

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n + goal;
    *vel = v - n * step;
}

void ClankHoverBoat_UpdatePush__FP4Moby(Moby *moby)
{
    HoverBoat *boat = moby->state;

    SpringTo(&boat->pushPos, &boat->pushVel, 0.0f, 7.0f * (1.0f / 25.0f), 0.79188955f);
    boat->velocity.x += boat->pushPos;
    if (fabsf(boat->pushPos) < 0.5f * (1.0f / 25.0f)) {
        boat->pushPos = 0.0f;
        boat->pushVel = 0.0f;
    }
}
