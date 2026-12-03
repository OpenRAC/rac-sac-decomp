/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

void Lvl02BoomSign_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *linkAddress;
    unsigned int index;

    index = 0;
    linkAddress = object->linkData + 8;
    MOBY_InitMobyLink__FP8MobyLinkb(object->linkData,0);
    do {
        MOBY_InitMobyLink__FP8MobyLinkb(linkAddress,0);
        index = index + 1;
        linkAddress = linkAddress + 4;
    } while (index < 2);
    return;
}
