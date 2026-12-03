struct ClankHoverBoatContent {
    unsigned char reserved_0[0x1F4];
    float field_1f4;
};

int IsPushed__21ClankHoverBoatContent(struct ClankHoverBoatContent *object)
{
    int value_1;

    value_1 = 1;
    if (!(fabsf(object->field_1f4) >= 0.016666668f)) {
        value_1 = 0;
    }
    return value_1;
}
