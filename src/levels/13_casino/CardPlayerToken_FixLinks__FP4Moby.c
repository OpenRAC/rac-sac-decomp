/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

int CardPlayerToken_FixLinks__FP4Moby(struct Moby *object)
{
    int linkResult;
    unsigned char *linkAddress;
    int iVar2;

    iVar2 = 3;
    linkAddress = object->linkData;
    do {
        linkResult = MOBY_InitMobyLink__FP8MobyLinkb(linkAddress,0);
        iVar2 = iVar2 + -1;
        linkAddress = linkAddress + 4;
    } while (-1 < iVar2);
    return linkResult;
}
