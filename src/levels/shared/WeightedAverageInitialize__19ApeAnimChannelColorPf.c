/* Clear the weighted color accumulator. */

struct ApeAnimChannelColor;

void WeightedAverageInitialize__19ApeAnimChannelColorPf(
    struct ApeAnimChannelColor *channel, float *sum)
{
    int index = 3;

    do {
        sum[index] = 0.0f;
        --index;
    } while (index >= 0);
}
