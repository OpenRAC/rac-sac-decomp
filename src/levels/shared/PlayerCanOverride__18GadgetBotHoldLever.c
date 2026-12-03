extern void * MOBY_GetMobyAnim__FPC4Moby(void *);

struct Object_4 {
    unsigned char reserved_0[0x10];
    void *field_10;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

int PlayerCanOverride__18GadgetBotHoldLever(struct Object *object)
{
    return MOBY_GetMobyAnim__FPC4Moby(object->field_4->field_10) != 0x18;
}
