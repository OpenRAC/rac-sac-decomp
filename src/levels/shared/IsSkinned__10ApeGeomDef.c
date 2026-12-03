struct Object_7C_10 {
    unsigned char reserved_0[0x34];
    int field_34;
    unsigned char reserved_38[0x8];
    int field_40;
};

struct Object_7C {
    unsigned char reserved_0[0x10];
    struct Object_7C_10 *field_10;
};

struct ApeGeomDef {
    unsigned char reserved_0[0x7C];
    struct Object_7C *field_7c;
};

int IsSkinned__10ApeGeomDef(struct ApeGeomDef *object)
{
    struct Object_7C_10 *object_1;

    object_1 = object->field_7c->field_10;
    if ((object_1->field_34 != 0) || (object_1->field_40 != 0)) {
        return 1;
    }
    return 0;
}
