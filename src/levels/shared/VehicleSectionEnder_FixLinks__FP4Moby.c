/* VehicleSectionEnder_FixLinks__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the moby link and the trigger link of the vehicle section
 * ender, and records the moby in the level's section ender slot.
 */

struct Moby;
struct MobyLink;
struct TriggerLink;

typedef struct VehicleSectionEnderMoby {
    char pad_00[0x54];
    char *links;                /* 0x54 */
} VehicleSectionEnderMoby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern struct Moby *D_L08_001F080C;

void VehicleSectionEnder_FixLinks__FP4Moby(struct Moby *self)
{
    VehicleSectionEnderMoby *moby = (VehicleSectionEnderMoby *)self;
    char *links = moby->links;

    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x4));
    D_L08_001F080C = self;
}
