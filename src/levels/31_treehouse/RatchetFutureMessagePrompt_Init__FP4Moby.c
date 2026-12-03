struct TriggerLink;
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
};

int RatchetFutureMessagePrompt_Init__FP4Moby(struct Moby *moby)
{
    return MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)moby->link_data) != 0;
}
