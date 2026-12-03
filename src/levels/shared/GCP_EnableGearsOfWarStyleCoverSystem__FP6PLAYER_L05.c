struct PlayerMoby {
    unsigned char reserved_0[0x54];
    int *field_54;
};

struct Player {
    unsigned char reserved_0[0x260];
    struct PlayerMoby *field_260;
    unsigned char reserved_264[0x88B];
    signed char field_aef;
};

void GCP_EnableGearsOfWarStyleCoverSystem__FP6PLAYER(struct Player *object)
{
    if (*object->field_260->field_54 != 0) {
        object->field_aef = 1;
    }
}
