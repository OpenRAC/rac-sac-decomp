struct ApePointInstance {
    unsigned char reserved[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10F1F0[];
extern void __6ApeObj15ApeEBaseObjType(void *object, int type);

struct ApePointInstance *__16ApePointInstance(struct ApePointInstance *object)
{
    __6ApeObj15ApeEBaseObjType(object, 10);
    object->vtable = D_FE_10F1F0;
    return object;
}
