int ApeClamp__H3ZiZUsZi_RCX01RCX11RCX21_X01(
    const int *value, const unsigned short *minimum, const int *maximum)
{
    int lower = *minimum;
    int input = *value;

    if (input >= lower) {
        int upper = *maximum;
        return upper >= input ? input : upper;
    }
    return lower;
}
