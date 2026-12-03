extern void Spotlight_Destroy__FP9Spotlight(void *);

struct Object {
    unsigned char reserved_0[0x58];
    void **field_58;
};

void Arena5SpotlightCtrl_Term__FP4Moby(struct Object *object)
{
    void *value_1;

    value_1 = *object->field_58;
    if (value_1 != 0) {
        Spotlight_Destroy__FP9Spotlight(value_1);
    }
}
