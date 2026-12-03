struct Object {
    unsigned char reserved[0x264];
    int field_264;
};

void func_L01_17D790(struct Object *object)
{
    object->field_264 &= ~0x10;
}
