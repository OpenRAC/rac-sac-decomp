/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern void Navigate_FixLinks__FP8Navigate(int);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(void *);

void HenchbotHS_FixLinks__FP4Moby(struct Moby *object)
{
    int linkAddress;

    linkAddress = (int)object->linkData;
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x34),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x38),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x44),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x48),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x4c),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x50),0);
    MOBY_InitCurveLink__FP9CurveLink((int *)(linkAddress + 0x3c));
    Navigate_FixLinks__FP8Navigate(linkAddress);
    return;
}
