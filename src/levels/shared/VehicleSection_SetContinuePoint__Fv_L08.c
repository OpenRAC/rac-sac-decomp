/* VehicleSection_SetContinuePoint__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the current section the continue point and remembers the section behind it, if there is one.
 */

struct Moby;

extern struct Moby *g_vsPCurrentSection;
extern struct Moby *D_L08_001F07F4;
extern struct Moby *D_L08_001F07FC;
extern void VehicleSection_SetContinuePoint__FP4Moby(struct Moby *section);

void VehicleSection_SetContinuePoint__Fv(void)
{
    VehicleSection_SetContinuePoint__FP4Moby(g_vsPCurrentSection);
    if (D_L08_001F07F4 != 0) {
        D_L08_001F07FC = D_L08_001F07F4;
    }
}
