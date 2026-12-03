struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Moby {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0xE];
    unsigned char *link_data;
};

int BoltCrankCam_Init__FP4Moby(struct Moby *moby)
{
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)moby->link_data, 0);
    moby->field_45 = 1;
    return 1;
}
