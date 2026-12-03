/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);

int VehicleChallengeController_FixLinks__FP4Moby(struct Moby *object)
{
    int linkResult;

    linkResult = MOBY_InitMobyLink__FP8MobyLinkb(object->linkData + 8,0);
    return linkResult;
}
