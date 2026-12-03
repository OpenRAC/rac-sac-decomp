struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
struct TriggerLink;
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
};

int AmoeboidAggroer_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;

    links = moby->link_data;
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)links);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    return 1;
}
