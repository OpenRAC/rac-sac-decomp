/* VehicleSection_RenderCallbackBackwards__F10DRAW_LayerPv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the visible vehicle sections and their obstacles, from the last one to the first.
 */

typedef struct SectionParams {
    char pad_00[0x0C];
    unsigned char group;        /* 0x0C */
} SectionParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    struct SectionParams *params;          /* 0x54 */
} Moby;

extern int VehicleSection_GetRenderingSections__FPP4Moby(Moby **sections);
extern void VehicleObstacle_Render__Fi(int group);
extern void MOBY_DrawMoby__FP4Mobyb(Moby *moby, int flag);

void VehicleSection_RenderCallbackBackwards__F10DRAW_LayerPv(int layer, void *data)
{
    Moby *sections[4];
    int i;

    for (i = VehicleSection_GetRenderingSections__FPP4Moby(sections) - 1; i >= 0; i--) {
        Moby *section = sections[i];

        VehicleObstacle_Render__Fi(section->params->group);
        MOBY_DrawMoby__FP4Mobyb(section, 0);
    }
}
