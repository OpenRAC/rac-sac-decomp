extern int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

struct Object {
    unsigned char reserved_0[0x54];
    int field_54;
};

int Level08Turret_FixedLink__FP4Moby(struct Object *object)
{
    int value_1;

    value_1 = object->field_54;
    MOBY_InitMobyLink__FP8MobyLinkb((unsigned char *)(value_1 + 4), 0);
    value_1 = MOBY_InitMobyLink__FP8MobyLinkb((unsigned char *)(value_1 + 8), 0);
    return value_1;
}
