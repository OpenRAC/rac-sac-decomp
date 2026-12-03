struct CurveLink;
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);
struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
    unsigned char reserved_58[0x18];
    int field_70;
};

int Lvl01Timing01_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;

    links = moby->link_data;
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x8));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0xC), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    moby->field_70 = 0;
    return 1;
}
