/* Resolve this object's links in their original order. */

struct MobyLink;
struct TriggerLink;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void Level10UberDoorLogic_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0xC), 0);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x10));
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x18));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x1C), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x20), 0);
}
