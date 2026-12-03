/* Resolve this object's links in their original order. */

struct TieLink;
struct TriggerLink;

extern unsigned int MOBY_InitTieLink__FP7TieLink(struct TieLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void Arena1Screwlevator_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitTieLink__FP7TieLink((struct TieLink *)links);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x4));
}
