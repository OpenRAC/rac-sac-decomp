struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
};

int Level01PenDoorLock_Init__FP4Moby(struct Moby *moby)
{
    return MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)moby->link_data, 0) != 0;
}
