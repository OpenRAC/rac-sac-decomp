struct ObjectVtable {
    unsigned char prefix[0x10];
    short release_adjustment;
    void (*release)(void *object);
};

struct Object {
    unsigned char prefix[0xC];
    const struct ObjectVtable *vtable;
};

struct Context {
    unsigned char prefix[0x4C];
    unsigned int field_4c;
    unsigned char reserved_50[0x18];
    unsigned int field_68;
    unsigned int field_6c;
    unsigned char reserved_70[8];
    unsigned char field_78;
    struct Object *object;
};

void func_L01_1189B8(struct Context *context)
{
    struct Object *object;

    context->field_4c = 0;
    object = context->object;
    context->field_68 = 0;
    context->field_78 = 0;
    context->field_6c = 0;
    if (object != 0) {
        const struct ObjectVtable *vtable = object->vtable;
        vtable->release((unsigned char *)object + vtable->release_adjustment);
        context->object = 0;
    }
}
