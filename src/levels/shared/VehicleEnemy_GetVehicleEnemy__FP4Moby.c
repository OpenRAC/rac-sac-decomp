/* VehicleEnemy_GetVehicleEnemy__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the enemy vehicle state of an object, or 0 when the object is not one
 * of the enemy vehicles.
 */

struct VehicleEnemy;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    struct VehicleEnemy *state;             /* 0x58 */
} Moby;

struct VehicleEnemy *VehicleEnemy_GetVehicleEnemy__FP4Moby(Moby *moby)
{
    switch (moby->type->id) {
    case 0x474327CE:
    case 0x49AF1A1A:
    case 0x564F5433:
    case 0x63991936:
    case 0x82A4A0ED:
    case 0x964444D5:
    case 0xB69D5A62:
    case 0xCC7FCF15:
    case 0xD12DFA65:
    case 0xD4F39797:
        return moby->state;
    }
    return 0;
}
