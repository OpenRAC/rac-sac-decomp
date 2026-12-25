/* VehicleFormation_AnyEnemiesInsideTrigger__FP4MobyPC7Trigger -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether any vehicle of a formation is inside a trigger.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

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
    char pad_3C[0x1C];
    FormationState *state;          /* 0x58 */
} Moby;

typedef struct Trigger Trigger;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

int VehicleFormation_AnyEnemiesInsideTrigger__FP4MobyPC7Trigger(Moby *self, const Trigger *trigger)
{
    FormationState *state = self->state;
    int i;

    for (i = 0; i < state->count; i++) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, &state->slots[i].vehicle->pos))
            return 1;
    }
    return 0;
}
