/* LEVEL13.REL 0x10CF48, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x10CF4A (32 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct MobyData {
    unsigned char reserved_0[0x11];
    unsigned char field_11;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

int WaitressTray_RemoveDrinkToServe__FP4Moby(struct Moby *object)
{
    int *value_1;
    int value_2;
    struct MobyData *object_1;

    object_1 = object->field_58;
    value_1 = object_1 + (object_1->field_11 * 4);
    value_2 = *value_1;
    *value_1 = 0;
    return value_2;
}
