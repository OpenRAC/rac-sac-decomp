/* Accumulate the four weighted color components. */

struct ApeAnimChannelColor {
    unsigned char prefix[0xC];
    unsigned char dirty;
    unsigned char padding[0x23];
    float current[4];
    float base[4];
};

void WeightedAverageAccumulate__19ApeAnimChannelColorPff(
    const struct ApeAnimChannelColor *channel, float *sum, float weight)
{
    const float *component = channel->current;
    int remaining = 3;

    do {
        float value = *component;
        --remaining;
        ++component;
        *sum += value * weight;
        ++sum;
    } while (remaining >= 0);
}
