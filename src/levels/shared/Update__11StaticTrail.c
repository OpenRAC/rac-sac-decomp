struct Object_14 {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

struct StaticTrail {
    unsigned char reserved_0[0xC];
    signed char field_c;
    unsigned char reserved_d[0x7];
    struct Object_14 *field_14;
};

void Update__11StaticTrail(struct StaticTrail *object)
{
    if (object->field_14->field_45 != 1) {
        object->field_c = 0;
    }
}
