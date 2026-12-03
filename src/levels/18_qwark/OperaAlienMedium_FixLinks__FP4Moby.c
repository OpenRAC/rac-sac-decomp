extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);
extern void Navigate_FixLinks__FP8Navigate(int);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(void *);

struct Object {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
    unsigned char reserved_46[0xE];
    int field_54;
};

void OperaAlienMedium_FixLinks__FP4Moby(struct Object *object)
{
    int value_1;

    if (object->field_45 != 1) {
        value_1 = object->field_54;
        MOBY_InitMobyLink__FP8MobyLinkb(value_1 + 0x34, 0);
        Navigate_FixLinks__FP8Navigate(value_1);
        MOBY_InitCurveLink__FP9CurveLink(value_1 + 0x3C);
    }
}
