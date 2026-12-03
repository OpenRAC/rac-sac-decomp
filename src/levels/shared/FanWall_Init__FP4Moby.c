struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
};

int FanWall_Init__FP4Moby(struct Moby *moby)
{
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)moby->link_data, 0);
    return 1;
}
