extern void MOBY_StopSound__FUi(unsigned int handle);

struct Object {
    unsigned char reserved_0[0x1C];
    int field_1c;
    unsigned char reserved_20[0x4];
    int field_24;
    unsigned char reserved_28[0x4];
    int field_2c;
};

void KillEffect__9MobyFlameP4Moby(struct Object *object)
{
    object->field_24 = 1;
    MOBY_StopSound__FUi(object->field_1c);
    object->field_2c = 0;
}
