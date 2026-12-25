/* VehicleSection_RenderCallbackForwards__F10DRAW_LayerPv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the section behind the current one when it is active, then the visible vehicle
 * sections from the first one to the last, each followed by its obstacles. The list of
 * visible sections starts with the active section behind, so that one is drawn twice.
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
extern Moby *D_L08_001F07F4;    /* the section behind the current one */

void VehicleSection_RenderCallbackForwards__F10DRAW_LayerPv(int layer, void *data)
{
    Moby *sections[4];
    int count;
    int i;

    if (D_L08_001F07F4 != 0 && D_L08_001F07F4->mode == 1) {
        MOBY_DrawMoby__FP4Mobyb(D_L08_001F07F4, 0);
        VehicleObstacle_Render__Fi(D_L08_001F07F4->params->group);
    }

    count = VehicleSection_GetRenderingSections__FPP4Moby(sections);
    for (i = 0; i < count; i++) {
        MOBY_DrawMoby__FP4Mobyb(sections[i], 0);
        VehicleObstacle_Render__Fi(sections[i]->params->group);
    }
}
