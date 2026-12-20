/* Level08FanController_FixLinks__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the link array at the object's link block and initializes its two
 * mobies links.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GadgetBot_FixLinks__FP4Moby.c.
 */
struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;   /* 0x54 */
    char pad_58[4];            /* 0x58 */
};

extern void GU_SetupMobyLinkArray__FP8MobyLinkUi(void *links, unsigned int count);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);

void Level08FanController_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *links;

    links = object->linkData;
    GU_SetupMobyLinkArray__FP8MobyLinkUi(links + 0x4, 5);
    MOBY_InitMobyLink__FP8MobyLinkb(links, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(links + 0x18, 0);
}
