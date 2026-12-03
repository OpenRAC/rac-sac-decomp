/* Resolve this object's links in their original order. */

struct MobyLink;
struct TieLink;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTieLink__FP7TieLink(struct TieLink *link);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void Arena3DoorBridgeCtrl_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitTieLink__FP7TieLink((struct TieLink *)links);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0);
}
