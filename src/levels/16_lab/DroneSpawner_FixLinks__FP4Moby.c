/* DroneSpawner_FixLinks__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the object's links in their original order: trigger, mob, navigate,
 * mob and curve and tie link entries of the link table.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/CanalHelpTextManager_FixLinks__FP4Moby.c.
 */

struct MobyLink;
struct TriggerLink;
struct CurveLink;
struct TieLink;
struct Navigate;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);
extern unsigned int MOBY_InitTieLink__FP7TieLink(struct TieLink *link);
extern void Navigate_FixLinks__FP8Navigate(struct Navigate *nav);

struct Moby {
    unsigned char reserved[0x54];
    unsigned char *link_data;
};

void DroneSpawner_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links = object->link_data;

    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)links);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x4));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0xC));
    Navigate_FixLinks__FP8Navigate((struct Navigate *)(links + 0x10));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x44), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x48), 0);
    MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)(links + 0x4C));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x5C), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x60), 0);
    MOBY_InitTieLink__FP7TieLink((struct TieLink *)(links + 0x64));
}
