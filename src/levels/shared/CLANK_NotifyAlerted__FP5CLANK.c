struct Object {
    unsigned char reserved_0[0x1010];
    float field_1010;
    int field_1014;
    int field_1018;
};

void CLANK_NotifyAlerted__FP5CLANK(struct Object *object)
{
    if (object->field_1018 <= 0) {
        object->field_1018 = 0x3C;
        object->field_1010 = -1.0f;
        object->field_1014 = 0;
    }
}
