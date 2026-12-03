extern void Spotlight_Destroy__FP9Spotlight(void *);

struct Object {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0x12];
    void **field_58;
};

void A5Spotlight_Off__FP4Mobyi(struct Object *object)
{
    void **value_1;
    void *value_2;

    value_1 = object->field_58;
    value_2 = *value_1;
    if (value_2 != 0) {
        Spotlight_Destroy__FP9Spotlight(value_2);
    }
    *value_1 = 0;
    object->field_45 = 0;
}
