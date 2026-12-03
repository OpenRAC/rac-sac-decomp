struct AglPtlColorTable {
    unsigned char reserved_0[0x10];
    float field_10;
};

void SetFadeOutTime__16AglPtlColorTableff(struct AglPtlColorTable *object, float argument_2, float argument_3)
{
    if (argument_3 > 0.00001f) {
        object->field_10 = (float) (argument_2 / argument_3);
        return;
    }
    object->field_10 = 1e8f;
}
