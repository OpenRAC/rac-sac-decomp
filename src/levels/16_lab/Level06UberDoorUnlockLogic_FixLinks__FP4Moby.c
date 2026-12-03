/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

int Level06UberDoorUnlockLogic_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *linkAddress;
    int linkResult;

    linkAddress = object->linkData;
    MOBY_InitMobyLink__FP8MobyLinkb(linkAddress,0);
    MOBY_InitMobyLink__FP8MobyLinkb(linkAddress + 4,0);
    MOBY_InitMobyLink__FP8MobyLinkb(linkAddress + 8,0);
    MOBY_InitMobyLink__FP8MobyLinkb(linkAddress + 0x10,0);
    linkResult = MOBY_InitMobyLink__FP8MobyLinkb(linkAddress + 0x14,0);
    return linkResult;
}
