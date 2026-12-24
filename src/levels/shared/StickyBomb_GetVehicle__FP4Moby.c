/* StickyBomb_GetVehicle__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the vehicle data of an object a sticky bomb can hang from, or 0 for
 * any other type of object.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x58 - 0x44];
    void *state;                /* 0x58 */
} Moby;

extern void *VehicleEnemy_GetVehicleEnemy__FP4Moby(Moby *moby);

void *StickyBomb_GetVehicle__FP4Moby(Moby *moby)
{
    switch (moby->type->id) {
    case 0x63991936:
    case 0x474327CE:
    case 0xD12DFA65:
    case 0xD4F39797:
    case 0xB69D5A62:
    case 0x964444D5:
        return VehicleEnemy_GetVehicleEnemy__FP4Moby(moby);
    case 0x8C087747:
    case 0x85FDADD9:
        return moby->state;
    }
    return 0;
}
