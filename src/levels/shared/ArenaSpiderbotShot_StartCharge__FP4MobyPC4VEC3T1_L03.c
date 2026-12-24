/* ArenaSpiderbotShot_StartCharge__FP4MobyPC4VEC3T1 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a shot that stays charging and prepares the parts orbiting it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct OrbitPart {
    VEC3 axisA; /* 0x00 */
    VEC3 axisB; /* 0x0C */
    float sine; /* 0x18 */
    float cosine; /* 0x1C */
    float stepSine; /* 0x20 */
    float stepCosine; /* 0x24 */
} OrbitPart;

typedef struct ShotState {
    struct Moby *owner; /* 0x00 */
    const void *unk_04; /* 0x04 */
    OrbitPart parts[3]; /* 0x08 */
    float charge; /* 0x80 */
    unsigned char charging; /* 0x84 */
} ShotState;

typedef struct Moby {
    char pad_00[0x58];
    ShotState *state; /* 0x58 */
} Moby;

extern Moby *ArenaSpiderbotShot_CreateMoby__FPC4VEC3T0(const VEC3 *position, const VEC3 *direction);
extern void ArenaSpiderbotShot_InitOrbitPart__FP9OrbitPart(OrbitPart *part);

Moby *ArenaSpiderbotShot_StartCharge__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *position, const VEC3 *direction)
{
    Moby *shot = ArenaSpiderbotShot_CreateMoby__FPC4VEC3T0(position, direction);

    if (shot != 0) {
        ShotState *state = shot->state;
        unsigned int i;

        for (i = 0; i < 3; i++) {
            ArenaSpiderbotShot_InitOrbitPart__FP9OrbitPart(&state->parts[i]);
        }
        state->owner = owner;
        state->charge = 0.0f;
        state->charging = 1;
    }
    return shot;
}
