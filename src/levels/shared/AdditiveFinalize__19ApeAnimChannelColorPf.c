/* Apply the four offsets to the base color. */

struct ApeAnimChannelColor {
    unsigned char prefix[0xC];
    unsigned char dirty;
    unsigned char padding[0x23];
    float components[8];
};

void AdditiveFinalize__19ApeAnimChannelColorPf(
    struct ApeAnimChannelColor *channel, const float *offset)
{
    float *component = channel->components;
    int remaining = 3;

    do {
        float amount = *offset;
        --remaining;
        ++offset;
        *component = amount + component[4];
        ++component;
    } while (remaining >= 0);
    channel->dirty = 1;
}
