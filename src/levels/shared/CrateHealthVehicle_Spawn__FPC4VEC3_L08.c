/* CrateHealthVehicle_Spawn__FPC4VEC3 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a vehicle health crate at a position, registers it with the vehicle
 * section and marks it as spawned.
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

typedef struct CrateHealthVehicleState {
    char pad_00[0x34];
    unsigned char spawned;      /* 0x34 */
} CrateHealthVehicleState;

typedef struct Moby {
    char pad_00[0x58];
    CrateHealthVehicleState *state;     /* 0x58 */
} Moby;

extern const MATRIX4 g_identityMatrix;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);

void CrateHealthVehicle_Spawn__FPC4VEC3(const VEC3 *pos)
{
    MATRIX4 matrix = g_identityMatrix;
    Moby *crate;

    matrix.pos.x = pos->x;
    matrix.pos.y = pos->y;
    matrix.pos.z = pos->z;
    crate = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x58B3DE40, 0x189A6DE7, &matrix, 0);
    if (crate != 0) {
        VehicleSection_RegisterDynamicMoby__FP4Moby(crate);
        crate->state->spawned = 1;
    }
}
