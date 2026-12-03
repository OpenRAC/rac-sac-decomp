struct State {
    unsigned char reserved[0x14];
    float remaining;
};

int CanActivate__11ArenaGetHit(const struct State *object)
{
    int eligible = 1;

    if (!(object->remaining <= 0.0f))
        eligible = 0;
    return eligible;
}
