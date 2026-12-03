struct Object {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

int func_L10_113558(struct Object *object)
{
    if (object->field_45 != 2) {
        object->field_45 = 1U;
    }
    return 1;
}
