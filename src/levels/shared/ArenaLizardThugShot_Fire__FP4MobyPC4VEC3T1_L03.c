/* ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a lizard thug shot: creates it at the given place with the given
 * velocity, records who fired it and clears its counters. Returns the shot,
 * or 0 when none could be created.
 */

struct Moby;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ThugShotState {
    struct Moby *owner;             /* 0x00 */
    char pad_04[4];
    int unk_08;                     /* 0x08 */
    char pad_0C[4];
    unsigned char unk_10;           /* 0x10 */
    unsigned char unk_11;           /* 0x11 */
} ThugShotState;

typedef struct Moby {
    char pad_00[0x58];
    ThugShotState *state;           /* 0x58 */
} Moby;

extern Moby *ArenaLizardThugShot_CreateMoby__FPC4VEC3T0(const VEC3 *position, const VEC3 *velocity);

Moby *ArenaLizardThugShot_Fire__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *position, const VEC3 *velocity)
{
    Moby *shot = ArenaLizardThugShot_CreateMoby__FPC4VEC3T0(position, velocity);

    if (shot != 0) {
        ThugShotState *state = shot->state;

        state->owner = owner;
        state->unk_10 = 0;
        state->unk_11 = 0;
        state->unk_08 = 0;
    }
    return shot;
}
