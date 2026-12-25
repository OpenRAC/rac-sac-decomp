/* MOBY_InitTriggerLink__FP11TriggerLink -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the trigger offset stored in a link into an address inside the level data.
 * Returns 0 when the link is empty.
 */

typedef struct TriggerLink {
    unsigned int trigger; /* 0x00, offset in the level data, then address */
} TriggerLink;

extern unsigned int G_bogDataTop;

int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link)
{
    if (link->trigger == 0) {
        return 0;
    }
    link->trigger = G_bogDataTop + link->trigger;
    return 1;
}
