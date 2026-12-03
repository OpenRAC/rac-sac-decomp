struct State {
    unsigned char reserved[0x14];
    float field_14;
};

int CanActivate__17ReaperBeast_Taunt(const struct State *object)
{
    int eligible = 1;

    if (!(object->field_14 > 25.0f))
        eligible = 0;
    return eligible;
}
