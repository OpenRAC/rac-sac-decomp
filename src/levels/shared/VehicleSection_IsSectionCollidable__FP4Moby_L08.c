/* VehicleSection_IsSectionCollidable__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a section is the current one, the next one or the previous one
 * while it is active.
 */

typedef struct Moby Moby;

typedef struct VehicleSectionParams {
    void *box;           /* 0x00 */
    Moby *next;          /* 0x04 */
    char pad_08[4];
    unsigned char group; /* 0x0C */
} VehicleSectionParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    VehicleSectionParams *params; /* 0x54 */
};

extern Moby *g_vsPCurrentSection;
extern Moby *D_L08_001F07F4; /* the section behind the current one */

int VehicleSection_IsSectionCollidable__FP4Moby(Moby *section)
{
    if (section == g_vsPCurrentSection
        || (g_vsPCurrentSection->params->next != 0 && section == g_vsPCurrentSection->params->next)) {
        return 1;
    }
    if (D_L08_001F07F4 != 0 && D_L08_001F07F4->mode == 1 && D_L08_001F07F4 == section) {
        return 1;
    }
    return 0;
}
