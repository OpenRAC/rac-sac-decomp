/* DamPowerup_Term__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the powerup from its neighbour list, then removes the object
 * from the lawnmower trigger collection.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaDamQwark_Term__FP4Moby.c.
 */

struct Object_58_0 {
    unsigned char reserved_0[0x14];
    void **field_14;
};

struct Object_58_2 {
    struct Object_58_0 *field_0;
    unsigned char reserved_4[0x10];
    void **field_14;
    void *field_18;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58_2 *field_58;
};

extern void *DamController_GetLawnmowerAvoids__Fv(void);
extern void TriggerCollection_Remove__FP4MobyP7Trigger(void *object, void *trigger);

void DamPowerup_Term__FP4Moby(struct Object *object)
{
    struct Object_58_2 *state;
    struct Object_58_0 *next;

    state = object->field_58;
    if (state->field_14 != 0) {
        *state->field_14 = state->field_0;
        next = state->field_0;
        if (next != 0) {
            next->field_14 = state->field_14;
        }
        state->field_14 = 0;
    }
    TriggerCollection_Remove__FP4MobyP7Trigger(DamController_GetLawnmowerAvoids__Fv(), &state->field_18);
}
