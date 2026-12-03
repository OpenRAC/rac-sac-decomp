/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

int GuardLaser_FixLinks__FP4Moby(struct Moby *object)
{
    int linkResult;
    int *entry;
    int *linkAddress;
    unsigned int index;

    index = 0;
    linkResult = (int)object->linkData;
    entry = (int *)(linkResult + 8);
    linkAddress = entry;
    do {
        if (*entry != 0) {
            MOBY_InitMobyLink__FP8MobyLinkb((unsigned char *)linkAddress,0);
        }
        index = index + 1;
        linkAddress = linkAddress + 1;
        entry = entry + 1;
    } while (index < 2);
    linkResult = MOBY_InitMobyLink__FP8MobyLinkb((unsigned char *)(linkResult + 0x20),0);
    return linkResult;
}
