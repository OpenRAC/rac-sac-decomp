/* VehicleSection_StartEnd__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the end section behind the sections that are already in use after the current one.
 * The link is stored even when the walk stopped at a section without parameters.
 */

struct SectionParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    struct SectionParams *params;          /* 0x54 */
} Moby;

typedef struct SectionParams {
    char pad_00[4];
    Moby *next;                 /* 0x04 */
} SectionParams;

extern Moby *g_vsPCurrentSection;
extern int D_L08_001F0804;      /* number of sections ahead */

void VehicleSection_StartEnd__FP4Moby(Moby *end)
{
    SectionParams *params = g_vsPCurrentSection->params;
    int i;

    for (i = 0; params != 0 && i < D_L08_001F0804; i++) {
        params = params->next->params;
    }
    params->next = end;
}
