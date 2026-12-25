/* VehicleSection_GetRenderingSections__FPi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lists the collision groups of the sections being drawn: the previous one while it is
 * active, then the current one and the active ones that follow it. Returns how
 * many there are.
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

int VehicleSection_GetRenderingSections__FPi(int *out)
{
    int count = 0;
    Moby *section = D_L08_001F07F4;

    if (section != 0 && section->mode == 1) {
        out[0] = section->params->group;
        count = 1;
    }
    section = g_vsPCurrentSection;
    do {
        VehicleSectionParams *params = section->params;

        out[count++] = params->group;
        section = params->next;
    } while (section != 0 && section->mode == 1);
    return count;
}
