struct Player {
    unsigned char reserved_0[0x264];
    int field_264;
};

void PLAYER_EnableUpdate__FP6PLAYERb(struct Player *object, int argument_2)
{
    object->field_264 = (int) ((object->field_264 & 0xFFFF7FFF) | ((argument_2 & 1) << 0xF));
}
