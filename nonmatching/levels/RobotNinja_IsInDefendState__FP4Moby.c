/* LEVEL4.REL 0x114228, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x114230 (24 bytes linked). Recover the original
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

int RobotNinja_IsInDefendState__FP4Moby(struct Moby *object)
{
    struct MobyData *object_1;

    object_1 = object->field_58;
    return object_1->field_24 == (int) (object_1 + 0x10C);
}
