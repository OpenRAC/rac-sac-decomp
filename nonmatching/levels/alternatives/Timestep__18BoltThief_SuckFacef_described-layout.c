/* LEVEL16.REL 0x0C8570, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0C8572 (60 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Input_4_10_58 {
    unsigned char reserved_0[0x54];
    int field_54;
};

struct Input_4_10 {
    unsigned char reserved_0[0x58];
    struct Input_4_10_58 *field_58;
};

struct Input_4 {
    unsigned char reserved_0[0x4];
    int field_4;
    unsigned char reserved_8[0x8];
    struct Input_4_10 *field_10;
};

struct Input {
    unsigned char reserved_0[0x4];
    struct Input_4 *field_4;
    unsigned char reserved_8[0x8];
    float field_10;
};

void Timestep__18BoltThief_SuckFacef(float argument_1, struct Input *input)
{
    struct Input_4_10_58 *object_1;

    object_1 = input->field_4->field_10->field_58;

    if ((object_1->field_54 == 0) && (input->field_4->field_4 != object_1 + 0x1d0)) {
        input->field_10 = input->field_10 + argument_1;
    }
    return;
}
