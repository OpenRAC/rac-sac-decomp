/* SanzHotSpotRenderVolumes__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the volume of every hot spot, last to first, as a cone or a cylinder.
 */

typedef struct SanzHotSpot {
    int shape; /* 0x00: 0 is a cone */
    char pad_04[0x4C];
} SanzHotSpot;

extern unsigned char s_sanzNumHotSpots;
extern SanzHotSpot s_sanzHotSpots[];

extern void SanzHotSpotRenderVolumeCone__FP11SanzHotSpot(SanzHotSpot *spot);
extern void SanzHotSpotRenderVolumeCylinder__FP11SanzHotSpot(SanzHotSpot *spot);

void SanzHotSpotRenderVolumes__Fv(void)
{
    unsigned char i = s_sanzNumHotSpots;

    while (--i != 0xFF) {
        SanzHotSpot *spot = &s_sanzHotSpots[i];

        if (spot->shape == 0) {
            SanzHotSpotRenderVolumeCone__FP11SanzHotSpot(spot);
        } else {
            SanzHotSpotRenderVolumeCylinder__FP11SanzHotSpot(spot);
        }
    }
}
