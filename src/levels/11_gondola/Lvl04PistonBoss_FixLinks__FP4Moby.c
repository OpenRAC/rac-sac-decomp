/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(void *);

unsigned int Lvl04PistonBoss_FixLinks__FP4Moby(struct Moby *object)
{
    int value;
    unsigned int uVar2;

    value = (int)object->linkData;
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(value + 0x20),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(value + 0x38),0);
    MOBY_InitCurveLink__FP9CurveLink((int *)(value + 0x24));
    MOBY_InitTriggerLink__FP11TriggerLink((int *)(value + 0x3c));
    MOBY_InitTriggerLink__FP11TriggerLink((int *)(value + 0x44));
    MOBY_InitTriggerLink__FP11TriggerLink((int *)(value + 0x48));
    uVar2 = MOBY_InitMobyLink__FP8MobyLinkb((int *)(value + 0x40),0);
    return uVar2;
}
