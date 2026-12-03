/* LEVEL4.REL 0x0BF8D0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0BF8D8 (52 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct MobyData {
    unsigned char reserved_0[0x24];
    int field_24;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

int Chuunin_IsInHitReact__FP4Moby(struct Moby *object)
{
    int value_1;
    struct MobyData *object_1;

    object_1 = object->field_58;
    value_1 = object_1->field_24;
    if ((value_1 == (object_1 + 0xD4)) || (value_1 == (object_1 + 0xEC)) || (value_1 == (object_1 + 0x164))) {
        return 1;
    }
    return 0;
}
