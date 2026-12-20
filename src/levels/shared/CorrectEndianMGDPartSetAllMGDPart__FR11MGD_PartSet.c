/* CorrectEndianMGDPartSetAllMGDPart__FR11MGD_PartSet -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps every part of a part set.
 */

struct MGD_Part {
    char pad_00[0x18];
};

struct MGD_PartSet {
    struct MGD_Part *parts; /* 0x00 */
    unsigned int count;     /* 0x04 */
};

extern void CorrectEndianMGDPart__FR8MGD_Part(struct MGD_Part *part);

void CorrectEndianMGDPartSetAllMGDPart__FR11MGD_PartSet(struct MGD_PartSet *set)
{
    unsigned int i;

    for (i = 0; i < set->count; i++)
        CorrectEndianMGDPart__FR8MGD_Part(&set->parts[i]);
}
