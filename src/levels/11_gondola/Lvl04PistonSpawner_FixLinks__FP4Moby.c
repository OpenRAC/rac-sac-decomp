/* Resolve this object's links in their original order. */

struct CurveLink;
struct MobyLink;
struct TriggerLink;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void Lvl04PistonSpawner_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x24));
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x28));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x40), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x44), 0);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x48));
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x4C));
}
