/* DamOilSpill_VehicleIsOnGround__FPC4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a vehicle stands on the ground: reads the flag of its state for
 * the known vehicle types and returns zero for everything else.
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_1A8210.c.
 */

struct DOVehicleSub {
    char pad_00[0x30];
    unsigned int key30;         /* 0x30 */
};

struct DOVehicleState {
    char pad_00[0x1E];
    unsigned char onGround;         /* 0x1E */
};

struct DOVehicleMoby {
    char pad_00[0x40];
    struct DOVehicleSub *sub40;     /* 0x40 */
    char pad_44[0x58 - 0x44];
    struct DOVehicleState *state;   /* 0x58 */
};

int DamOilSpill_VehicleIsOnGround__FPC4Moby(const struct DOVehicleMoby *moby)
{
    const struct DOVehicleState *state;

    switch (moby->sub40->key30) {
    case 0x474327CEu:
    case 0x49AF1A1Au:
    case 0x63991936u:
    case 0xD12DFA65u:
        state = moby->state;
        break;
    case 0x8C087747u:
        return moby->state->onGround;
    default:
        return 0;
    }
    return state->onGround;
}
