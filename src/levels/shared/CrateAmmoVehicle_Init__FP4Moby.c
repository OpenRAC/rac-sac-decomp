/* CrateAmmoVehicle_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a vehicle ammo crate: common crate content, no distance limits and no
 * velocity.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CrateAmmoVehicleState {
    char common_00[0x18];
    VEC3 velocity;              /* 0x18 */
    unsigned char spawned;      /* 0x24 */
} CrateAmmoVehicleState;

typedef struct Moby {
    char pad_00[0x58];
    CrateAmmoVehicleState *state;       /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance; /* 0x76 */
    unsigned char updateDistance;       /* 0x77 */
} Moby;

extern void CrateShared_Init__FP4MobyP18CrateCommonContent(Moby *self, CrateAmmoVehicleState *content);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

int CrateAmmoVehicle_Init__FP4Moby(Moby *self)
{
    CrateAmmoVehicleState *state = self->state;

    CrateShared_Init__FP4MobyP18CrateCommonContent(self, state);
    self->flags |= 0x400;
    self->drawDistance = 0;
    self->updateDistance = 0;
    Set(&state->velocity, 0.0f, 0.0f, 0.0f);
    state->spawned = 0;
    self->flags |= 0x20;
    return 1;
}
