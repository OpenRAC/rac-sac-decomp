/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern void Navigate_FixLinks__FP8Navigate(int);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(void *);

unsigned int SensorDog_FixLinks__FP4Moby(struct Moby *object)
{
    int linkAddress;
    unsigned int index;
    int *arg0_00;
    unsigned int uVar2;

    uVar2 = 0;
    linkAddress = (int)object->linkData;
    arg0_00 = (int *)(linkAddress + 0x38);
    Navigate_FixLinks__FP8Navigate(linkAddress);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x34),0);
    do {
        uVar2 = uVar2 + 1;
        MOBY_InitCurveLink__FP9CurveLink(arg0_00);
        arg0_00 = arg0_00 + 1;
    } while (uVar2 < 4);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x54),0);
    index = MOBY_InitTriggerLink__FP11TriggerLink((int *)(linkAddress + 0x58));
    return index;
}
