struct State {
    unsigned char reserved[0xC];
    float field_c;
};

int CanActivate__18OperaAlienLargeBud(const struct State *object)
{
    int eligible = 1;

    if (!(object->field_c >= 30.0f))
        eligible = 0;
    return eligible;
}
