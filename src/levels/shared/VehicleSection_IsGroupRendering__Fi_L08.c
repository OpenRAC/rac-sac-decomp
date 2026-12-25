/* VehicleSection_IsGroupRendering__Fi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a collision group belongs to the current section or to one of the
 * active sections that follow it.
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

int VehicleSection_IsGroupRendering__Fi(int group)
{
    Moby *section = g_vsPCurrentSection;

    do {
        if (section->params->group == group) {
            return 1;
        }
        section = section->params->next;
    } while (section != 0 && section->mode == 1);
    return 0;
}
