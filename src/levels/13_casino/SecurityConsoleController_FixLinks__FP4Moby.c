/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern unsigned int GU_SetupMobyLinkArray__FP8MobyLinkUi(int, unsigned int);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

unsigned int SecurityConsoleController_FixLinks__FP4Moby(struct Moby *object)
{
    int linkAddress;
    unsigned int index;

    linkAddress = (int)object->linkData;
    GU_SetupMobyLinkArray__FP8MobyLinkUi(linkAddress,3);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0xc),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x10),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x14),0);
    index = MOBY_InitMobyLink__FP8MobyLinkb((int *)(linkAddress + 0x18),0);
    return index;
}
