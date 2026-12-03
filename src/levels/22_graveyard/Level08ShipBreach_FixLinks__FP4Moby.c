/* Resolve the object's linked reference. */

struct MobyLink;

struct Moby {
    unsigned char prefix[0x54];
    struct MobyLink *link;
};

extern int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int activeOnly);

void Level08ShipBreach_FixLinks__FP4Moby(struct Moby *self)
{
    MOBY_InitMobyLink__FP8MobyLinkb(self->link, 0);
}
