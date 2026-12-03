struct Object_4 {
    unsigned char reserved_0[0xC];
    float *field_c;
};

struct BasicPlayAnim {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Update__13BasicPlayAnimf(struct BasicPlayAnim *object)
{
    float *value_1;

    value_1 = object->field_4->field_c;
    *value_1 += 0.033333335f;
}
