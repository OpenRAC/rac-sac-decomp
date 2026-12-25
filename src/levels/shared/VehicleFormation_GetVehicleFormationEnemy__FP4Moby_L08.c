/* VehicleFormation_GetVehicleFormationEnemy__FP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the state of an enemy vehicle of one of seven kinds, or null for any other.
 * As in the retail code, three more kinds are tested by name although they return the
 * same null as all unknown kinds.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

void *VehicleFormation_GetVehicleFormationEnemy__FP4Moby(Moby *self)
{
    switch (self->type->id) {
    case 0x474327CE:
    case 0x63991936:
    case 0x82A4A0ED:
    case 0x964444D5:
    case 0xB69D5A62:
    case 0xD12DFA65:
    case 0xD4F39797:
        return self->state;
    case 0x49AF1A1A:
    case 0xCC7FCF15:
    case 0xE7E357DC:
        return 0;
    default:
        return 0;
    }
}
