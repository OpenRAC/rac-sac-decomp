/* LEVEL27.REL 0x0BDE50, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0BDE6C (56 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct MobyData {
    unsigned char reserved_0[0x28];
    int field_28;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
    unsigned char reserved_5c[0x8];
    int field_64;
};

int CactusPirate_CanBeSpongeTarget__FP4Moby(struct Moby *object)
{
    int value_1;
    struct MobyData *object_1;

    value_1 = object->field_64 & 7;
    if (value_1 == 1) {
        object_1 = object->field_58;
        return ((object_1->field_28 ^ (int) (object_1 + 0x38)) != 0) ? value_1 : 0;
    }
    return 0;
}
