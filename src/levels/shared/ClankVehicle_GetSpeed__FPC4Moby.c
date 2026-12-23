/* ClankVehicle_GetSpeed__FPC4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the speed of Clank's vehicle: the length of its velocity.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ClankVehicleState {
    char pad_00[0x34];
    VEC3 velocity;                  /* 0x34 */
} ClankVehicleState;

typedef struct Moby {
    char pad_00[0x58];
    ClankVehicleState *state;       /* 0x58 */
} Moby;

extern float sqrtf(float x);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

float ClankVehicle_GetSpeed__FPC4Moby(const Moby *self)
{
    return Length(&self->state->velocity);
}
