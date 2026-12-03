extern int D_L19_260F10;
extern void MOBY_StopSound__FUi(int);

struct Object_58 {
    unsigned char reserved_0[0x8];
    signed char field_8;
    unsigned char reserved_9[0x3];
    int field_c;
};

struct Object {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0x12];
    struct Object_58 *field_58;
};

void Lvl07Pipe_Close__FP4Mobyb(struct Object *object, int argument_2)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;
    if (argument_2 != 0) {
        object->field_45 = 2;
        object_1->field_8 = 0;
    } else {
        object->field_45 = 1;
    }
    MOBY_StopSound__FUi(object_1->field_c);
    object_1->field_c = (int) D_L19_260F10;
}
