/* LEVEL24.REL 0x0B8A50, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0B8A64 (92 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

extern int D_L24_20B190;

struct Object_58 {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    unsigned char reserved_28[0x4];
    signed char field_2c;
    unsigned char reserved_2d[0x3];
    int field_30;
    int field_34;
    unsigned char reserved_38[0x8];
    int field_40;
};

struct Object {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0x12];
    struct Object_58 *field_58;
    unsigned char reserved_5c[0x14];
    float field_70;
};

int GCLASER_Init__FP4Moby(struct Object *object)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;
    object->field_70 = 150.0f;
    object->field_45 = 0;
    object_1->field_30 = 0;
    object_1->field_0 = 0;
    object_1->field_4 = 0;
    object_1->field_8 = 0;
    object_1->field_c = 0;
    object_1->field_10 = 0;
    object_1->field_14 = 0;
    object_1->field_18 = 0;
    object_1->field_1c = 0;
    object_1->field_20 = 0;
    object_1->field_24 = 0;
    object_1->field_34 = 0;
    object_1->field_2c = 0;
    object_1->field_40 = (int) D_L24_20B190;
    return 1;
}
