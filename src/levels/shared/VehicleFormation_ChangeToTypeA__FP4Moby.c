/* VehicleFormation_ChangeToTypeA__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a formation into the first kind and gives its two vehicles their sides, by
 * which of them has the smaller x.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct FormationParams {
    struct Moby *next;              /* 0x00 */
    float duration;                 /* 0x04 */
    char pad_08[5];
    unsigned char formation;        /* 0x0D */
} FormationParams;

typedef struct FormationSlot {
    struct Moby *vehicle;           /* 0x00 */
    int side;                       /* 0x04 */
} FormationSlot;

typedef struct FormationState {
    FormationSlot slots[3];         /* 0x00 */
    int count;                      /* 0x18 */
} FormationState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    FormationParams *params;        /* 0x54 */
    FormationState *state;          /* 0x58 */
} Moby;

void VehicleFormation_ChangeToTypeA__FP4Moby(Moby *self)
{
    FormationState *state = self->state;

    self->params->formation = 0;
    if (state->slots[0].vehicle != 0 && state->slots[1].vehicle != 0) {
        if (state->slots[0].vehicle->pos.x <= state->slots[1].vehicle->pos.x) {
            state->slots[0].side = 1;
            state->slots[1].side = 0;
        } else {
            state->slots[0].side = 0;
            state->slots[1].side = 1;
        }
    }
}
