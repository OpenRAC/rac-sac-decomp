/* SkierLaser_Shoot__FPC4VEC3T0P4MobyT2 -- 276 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a laser bolt at a position with a direction, and gives it the motion
 * of the vehicle it is shot from, or of its owner when there is none.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;
struct MATRIX4;

typedef struct SkierLaserState {
    struct Moby *owner;         /* 0x00 */
    struct Moby *vehicle;       /* 0x04 */
    VEC3 offset;                /* 0x08 */
    float speed;                /* 0x14 */
} SkierLaserState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 direction;             /* 0x20 */
    float unk_2C;               /* 0x2C */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    SkierLaserState *state;     /* 0x58 */
    char pad_5C[0x14];
    float life;                 /* 0x70 */
} Moby;

typedef struct SkierVehicle {
    char pad_00[0x44];
    VEC3 velocity;              /* 0x44 */
} SkierVehicle;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const struct MATRIX4 *m, int n);
extern SkierVehicle *SkierLaser_GetVehicle__FP4Moby(Moby *moby);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void SkierLaser_Shoot__FPC4VEC3T0P4MobyT2(const VEC3 *pos, const VEC3 *direction, Moby *owner, Moby *vehicle)
{
    Moby *laser = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x54F37362, 0x54F37362, 0, 0);

    if (laser != 0) {
        SkierLaserState *state = laser->state;
        SkierVehicle *source;

        CopyVec(&laser->pos, pos);
        CopyVec(&laser->direction, direction);
        laser->unk_2C = 1.0f;
        state->owner = owner;
        state->vehicle = vehicle;
        state->speed = 0.0f;
        source = vehicle != 0 ? SkierLaser_GetVehicle__FP4Moby(vehicle) : SkierLaser_GetVehicle__FP4Moby(owner);
        CopyVec(&state->offset, &source->velocity);
        laser->life = 125.0f;
    }
}
