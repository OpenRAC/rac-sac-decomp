/* GU_SetupTriggerLinkArray__FP11TriggerLinkUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes each trigger link of an array in turn, stopping at the first
 * one that fails, and returns how many were initialized.
 */

struct TriggerLink {
    int trigger; /* 0x00 */
};

extern int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

unsigned int GU_SetupTriggerLinkArray__FP11TriggerLinkUi(struct TriggerLink *links, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        if (!MOBY_InitTriggerLink__FP11TriggerLink(links)) {
            break;
        }
        links++;
    }
    return i;
}
