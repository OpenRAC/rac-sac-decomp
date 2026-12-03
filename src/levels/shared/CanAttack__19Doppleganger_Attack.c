struct State {
    unsigned char reserved[0xC];
    float remaining;
};

int CanAttack__19Doppleganger_Attack(const struct State *object)
{
    int eligible = 1;

    if (!(object->remaining <= 0.0f))
        eligible = 0;
    return eligible;
}
