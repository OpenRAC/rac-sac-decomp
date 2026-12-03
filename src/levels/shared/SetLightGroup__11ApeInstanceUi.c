struct ApeInstance {
    unsigned char prefix[0x110];
    unsigned long long *render_state;
    unsigned int light_group;
};

void SetLightGroup__11ApeInstanceUi(struct ApeInstance *instance, unsigned int group)
{
    unsigned long long *state = instance->render_state;

    instance->light_group = group;
    if (state != 0)
        *state &= ~1ULL;
}
