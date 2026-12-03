/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

int Lvl07CraneCrate_FixLinks__FP4Moby(struct Moby *object)
{
    int linkResult;

    linkResult = (int)object->linkData;
    MOBY_InitMobyLink__FP8MobyLinkb((unsigned char *)(linkResult + 4),0);
    MOBY_InitMobyLink__FP8MobyLinkb((unsigned char *)(linkResult + 8),0);
    linkResult = MOBY_InitMobyLink__FP8MobyLinkb((unsigned char *)(linkResult + 0xc),0);
    return linkResult;
}
