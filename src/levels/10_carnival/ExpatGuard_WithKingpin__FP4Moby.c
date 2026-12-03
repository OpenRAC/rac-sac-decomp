struct Moby {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

int ExpatGuard_WithKingpin__FP4Moby(struct Moby *object)
{
    unsigned char value_1;

    value_1 = object->field_45;
    if ((value_1 == 0) || (value_1 == 3)) {
        return 1;
    }
    return 0;
}
