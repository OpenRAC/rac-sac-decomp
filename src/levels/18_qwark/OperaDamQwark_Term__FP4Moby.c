/* OperaDamQwark_Term__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the object from its neighbour list, removes its enemy target and
 * destroys its spotlight if one exists.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Lvl04Gondola_Term__FP4Moby.c.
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

extern void ENEMYTARGET_RemoveTarget__FPC4Moby(const struct Object *object);
extern void Spotlight_Destroy__FP9Spotlight(void *spotlight);

void OperaDamQwark_Term__FP4Moby(struct Object *object)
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
    ENEMYTARGET_RemoveTarget__FPC4Moby(object);
    if (state->field_18 != 0) {
        Spotlight_Destroy__FP9Spotlight(state->field_18);
    }
}
