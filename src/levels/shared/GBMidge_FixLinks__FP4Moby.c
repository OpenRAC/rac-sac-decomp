/* Resolve this object's links in their original order. */

struct MobyLink;
struct TriggerLink;
struct Navigate;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern void Navigate_FixLinks__FP8Navigate(struct Navigate *link);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void GBMidge_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    Navigate_FixLinks__FP8Navigate((struct Navigate *)links);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x34), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x38), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x3C), 0);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x40));
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x44));
}
