struct PlayerMoby {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Player {
    unsigned char reserved_0[0x260];
    struct PlayerMoby *field_260;
};

void QWARK_Show__FP6PLAYERb(struct Player *object, int argument_2)
{
    struct PlayerMoby *object_1;

    object_1 = object->field_260;
    object_1->field_64 = (int) ((object_1->field_64 & ~0x20) | (((argument_2 ^ 1) & 1) << 5));
}
