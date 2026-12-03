/* LEVEL19.REL 0x0F0590, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0F05B8 (112 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

extern int D_L19_260F10;
extern int GLOBALVARS_IsDoorOpen__FUi(int);

struct Object_54_0 {
    unsigned char reserved_0[0x34];
    float field_34;
};

struct Object_54_24 {
    unsigned char reserved_0[0x34];
    float field_34;
};

struct Object_54 {
    struct Object_54_0 *field_0;
    unsigned char reserved_4[0x20];
    struct Object_54_24 *field_24;
};

struct Object_58 {
    int field_0;
    signed char field_4;
    unsigned char reserved_5[0x3];
    int field_8;
    float field_c;
    float field_10;
    int field_14;
};

struct Object {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0xE];
    struct Object_54 *field_54;
    struct Object_58 *field_58;
    int field_5c;
};

int Lvl07BoltMakerController_Init__FP4Moby(struct Object *object)
{
    struct Object_54 *object_2;
    struct Object_58 *object_1;

    object_1 = object->field_58;
    object_2 = object->field_54;
    object_1->field_4 = 0;
    object_1->field_8 = 0;
    object_1->field_0 = 0;
    object_1->field_c = (float) object_2->field_0->field_34;
    object_1->field_10 = (float) object_2->field_24->field_34;
    object_1->field_14 = (int) D_L19_260F10;
    if (GLOBALVARS_IsDoorOpen__FUi(object->field_5c) != 0) {
        object->field_45 = 7;
    }
    return 1;
}
