/* CrateAmmoVehicle_Spawn__FPC4VEC3 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a vehicle ammo crate at a position, registers it with the vehicle section
 * and marks it as spawned.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CrateHealthVehicle_Spawn__FPC4VEC3_L08.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct CrateAmmoVehicleState {
    char pad_00[0x24];
    unsigned char spawned;      /* 0x24 */
} CrateAmmoVehicleState;

typedef struct Moby {
    char pad_00[0x58];
    CrateAmmoVehicleState *state;     /* 0x58 */
} Moby;

extern const MATRIX4 g_identityMatrix;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);

void CrateAmmoVehicle_Spawn__FPC4VEC3(const VEC3 *pos)
{
    MATRIX4 matrix = g_identityMatrix;
    Moby *crate;

    matrix.pos.x = pos->x;
    matrix.pos.y = pos->y;
    matrix.pos.z = pos->z;
    crate = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x6A1C6CB2, 0x13AF245F, &matrix, 0);
    if (crate != 0) {
        VehicleSection_RegisterDynamicMoby__FP4Moby(crate);
        crate->state->spawned = 1;
    }
}
