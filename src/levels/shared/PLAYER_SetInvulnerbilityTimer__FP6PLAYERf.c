extern unsigned int fptoui(float);

struct Object {
    unsigned char reserved_0[0x28C];
    unsigned int field_28c;
};

void PLAYER_SetInvulnerbilityTimer__FP6PLAYERf(struct Object *object, float argument_2)
{
    object->field_28c = fptoui(2.0f * argument_2);
}
