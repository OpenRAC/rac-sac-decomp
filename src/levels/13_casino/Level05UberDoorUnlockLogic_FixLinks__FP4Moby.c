/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *, int);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *);

unsigned int Level05UberDoorUnlockLogic_FixLinks__FP4Moby(struct Moby *object)
{
    int value;
    unsigned int uVar2;

    value = (int)object->linkData;
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(value + 4),0);
    MOBY_InitMobyLink__FP8MobyLinkb((int *)(value + 8),0);
    uVar2 = MOBY_InitTriggerLink__FP11TriggerLink((int *)(value + 0xc));
    return uVar2;
}
