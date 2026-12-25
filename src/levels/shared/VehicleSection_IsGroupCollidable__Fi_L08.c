/* VehicleSection_IsGroupCollidable__Fi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a collision group belongs to the current section, the next one or
 * the previous one while it is active. Group 0 always collides.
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

int VehicleSection_IsGroupCollidable__Fi(int group)
{
    VehicleSectionParams *params = g_vsPCurrentSection->params;

    if (group == 0 || params->group == group || (params->next != 0 && params->next->params->group == group)) {
        return 1;
    }
    if (D_L08_001F07F4 != 0 && D_L08_001F07F4->mode == 1 && D_L08_001F07F4->params->group == group) {
        return 1;
    }
    return 0;
}
