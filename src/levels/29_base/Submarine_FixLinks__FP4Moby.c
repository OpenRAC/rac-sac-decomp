/* Resolve this object's links in their original order. */

struct CurveLink;
struct MobyLink;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void Submarine_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x4));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0);
}
