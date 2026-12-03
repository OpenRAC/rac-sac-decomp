struct Input_18 {
    unsigned char reserved_0[0x1C];
    void *field_1c;
};

struct Input_1C {
    unsigned char reserved_0[0x18];
    void *field_18;
};

struct AnimatedFire {
    unsigned char reserved_0[0x40C];
    int field_40c;
};

struct Operand {
    unsigned char reserved_0[0x18];
    struct Input_18 *field_18;
    struct Input_1C *field_1c;
};

void Remove__12AnimatedFireP16AnimatedFireCard(struct AnimatedFire *object, struct Operand *operand)
{
    struct Input_18 *object_1;

    object->field_40c = (int) (object->field_40c - 1);
    operand->field_1c->field_18 = (void *) operand->field_18;
    object_1 = operand->field_18;
    if (object_1 != 0) {
        object_1->field_1c = (void *) operand->field_1c;
    }
}
