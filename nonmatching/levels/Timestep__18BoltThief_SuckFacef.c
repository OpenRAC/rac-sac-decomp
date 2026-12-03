/* LEVEL16.REL 0x0C8570, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0C857A (60 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Object_4_10_58 {
    unsigned char reserved_0[0x54];
    int field_54;
};

struct Object_4_10 {
    unsigned char reserved_0[0x58];
    struct Object_4_10_58 *field_58;
};

struct Object_4 {
    unsigned char reserved_0[0x4];
    int field_4;
    unsigned char reserved_8[0x8];
    struct Object_4_10 *field_10;
};

struct BoltThief_SuckFace {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x8];
    float field_10;
};

void Timestep__18BoltThief_SuckFacef(struct BoltThief_SuckFace *object, float argument_2)
{
    struct Object_4 *object_1;
    struct Object_4_10_58 *object_2;

    object_1 = object->field_4;
    object_2 = object_1->field_10->field_58;
    if ((object_2->field_54 == 0) && (object_1->field_4 != (object_2 + 0x1D0))) {
        object->field_10 = (float) (object->field_10 + argument_2);
    }
}
