float ApeClamp__H3ZfZfZf_RCX01RCX11RCX21_X01(
    const float *value, const float *minimum, const float *maximum)
{
    float input = *value;
    float limit = *minimum;

    if (!(input < limit)) {
        limit = *maximum;
        if (!(limit < input))
            limit = input;
    }
    return limit;
}
