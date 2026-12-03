struct AglIPtlContainer {
    unsigned char reserved_0[0x40];
    long long field_40;
};

void SetUpdateEnable__16AglIPtlContainerb(struct AglIPtlContainer *object, int argument_2)
{
    object->field_40 = (long long) ((object->field_40 & ~1) | (argument_2 & 1));
}
