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

unsigned int RobotNinja_FixLinks__FP4Moby(struct Moby *object)
{
    int linkAddress;
    unsigned int index;

    linkAddress = (int)object->linkData;
    Navigate_FixLinks__FP8Navigate(linkAddress);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x38),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x34),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x3c),0);
    MOBY_InitCurveLink__FP9CurveLink((int *)(linkAddress + 0x40));
    MOBY_InitTriggerLink__FP11TriggerLink((int *)(linkAddress + 0x48));
    index = MOBY_InitTriggerLink__FP11TriggerLink((int *)(linkAddress + 0x4c));
    return index;
}
