struct Player {
    unsigned char reserved_0[0x274];
    float field_274;
    float field_278;
};

int PLAYER_CanHeal__FP6PLAYER(struct Player *object)
{
    int value_1;

    value_1 = 1;
    if (object->field_274 == object->field_278) {
        value_1 = 0;
    }
    return value_1;
}
