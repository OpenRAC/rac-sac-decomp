/* Resolve this object's links in their original order. */

struct CurveLink;
struct TieLink;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);
extern unsigned int MOBY_InitTieLink__FP7TieLink(struct TieLink *link);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void Arena2EnemySpawner_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)links);
    MOBY_InitTieLink__FP7TieLink((struct TieLink *)(links + 0x4));
}
