/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern void Navigate_FixLinks__FP8Navigate(int);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

unsigned int GadgetBot_FixLinks__FP4Moby(struct Moby *object)
{
    int linkAddress;
    unsigned int index;

    linkAddress = (int)object->linkData;
    Navigate_FixLinks__FP8Navigate(linkAddress);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x34),0);
    index = MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x38),0);
    return index;
}
