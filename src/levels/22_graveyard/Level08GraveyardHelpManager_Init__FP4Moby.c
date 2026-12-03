struct TriggerLink;
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
};

int Level08GraveyardHelpManager_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;

    links = moby->link_data;
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)links);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x4));
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x8));
    return 1;
}
