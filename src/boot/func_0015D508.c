struct InitializedData {
    unsigned char reserved_00[4];
    unsigned int field_04;
    unsigned char reserved_08[4];
    const void *vtable;
};

extern unsigned char D_00201850[];

struct InitializedData *func_0015D508(struct InitializedData *object)
{
    object->field_04 = 0;
    object->vtable = D_00201850;
    return object;
}
