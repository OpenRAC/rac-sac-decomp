extern void sceVif1PkAddCode(void *, int);

struct Object {
    unsigned char reserved_0[0x4];
    void *field_4;
    unsigned char reserved_8[0x50];
    int field_58;
};

void BuildEndPacket__18AglPs2BuildMeshInf(struct Object *object)
{
    sceVif1PkAddCode(object->field_4, 0x13000000);
    sceVif1PkAddCode(object->field_4, 0x17000000);
    sceVif1PkAddCode(object->field_4, 0x13000000);
    object->field_58 = 0;
}
