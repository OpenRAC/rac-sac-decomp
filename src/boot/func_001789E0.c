struct Object {
    int field_0;
    int field_4;
};

unsigned int func_001789E0(struct Object *object)
{
    return (unsigned int) (object->field_0 - object->field_4) >> 4;
}
