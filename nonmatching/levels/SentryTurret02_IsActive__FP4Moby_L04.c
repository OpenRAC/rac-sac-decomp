/* LEVEL4.REL 0x118600, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x118608 (24 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct MobyData {
    unsigned char reserved_0[0x14];
    int field_14;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

int SentryTurret02_IsActive__FP4Moby(struct Moby *object)
{
    struct MobyData *object_1;

    object_1 = object->field_58;
    return object_1->field_14 != (int) (object_1 + 0x24);
}
