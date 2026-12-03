struct Object {
    unsigned char reserved[0x1F8];
    float field_1f8;
};

int IsPushed__20ClankHoverCarContent(const struct Object *object)
{
    int eligible = 1;

    if (!(object->field_1f8 > 0.0f))
        eligible = 0;
    return eligible;
}
