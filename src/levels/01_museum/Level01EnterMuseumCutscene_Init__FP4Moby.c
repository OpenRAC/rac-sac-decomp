/* Level01EnterMuseumCutscene_Init__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the object's flag byte, initialises its trigger link and, when that
 * succeeds, sets up the link array, records the flag byte and clears the
 * word pointed to by the runtime slot.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/CardWeaponEvent_Init__FP4Moby.c.
 */

struct MobyLink;
struct TriggerLink;

struct Moby {
    unsigned char pad00[0x45];
    unsigned char flag45;   /* 0x45 */
    unsigned char flag46;   /* 0x46 */
    unsigned char pad47[0x54 - 0x47];
    unsigned char *links;   /* 0x54 */
    int *runtime;           /* 0x58 */
};

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern unsigned int GU_SetupMobyLinkArray__FP8MobyLinkUi(struct MobyLink *links, unsigned int count);

int Level01EnterMuseumCutscene_Init__FP4Moby(struct Moby *object)
{
    unsigned char *links;
    int *runtime;

    links = object->links;
    object->flag45 = 0;
    runtime = object->runtime;
    if (MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)links) == 0)
        return 0;
    object->flag46 = GU_SetupMobyLinkArray__FP8MobyLinkUi((struct MobyLink *)(links + 4), 7);
    *runtime = 0;
    return 1;
}
