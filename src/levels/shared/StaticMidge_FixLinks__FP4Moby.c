/* Resolve this object's links in their original order. */

struct CurveLink;
struct MobyLink;
struct TriggerLink;
struct Navigate;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern void Navigate_FixLinks__FP8Navigate(struct Navigate *link);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void StaticMidge_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    Navigate_FixLinks__FP8Navigate((struct Navigate *)links);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x38), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x34), 0);
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x3C));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x58), 0);
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x60));
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x5C));
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x50));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x74), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x64), 0);
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x6C));
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x70));
}
