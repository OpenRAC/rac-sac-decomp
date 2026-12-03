/* Resolve this object's links in their original order. */

struct CurveLink;
struct MobyLink;
struct Navigate;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern void Navigate_FixLinks__FP8Navigate(struct Navigate *link);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void OperaAlienLarge_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x34), 0);
    Navigate_FixLinks__FP8Navigate((struct Navigate *)links);
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x3C));
}
