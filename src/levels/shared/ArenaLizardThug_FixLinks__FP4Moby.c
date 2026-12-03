/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern void Navigate_FixLinks__FP8Navigate(int);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

void ArenaLizardThug_FixLinks__FP4Moby(struct Moby *object)
{
    int linkAddress;

    linkAddress = (int)object->linkData;
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x7c),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x78),0);
    Navigate_FixLinks__FP8Navigate(linkAddress);
    return;
}
