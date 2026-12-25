/* VehicleSection_RegisterDynamicMoby__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a moby to the list of dynamic mobys of the vehicle section.
 */

struct Moby;

extern int D_L08_001F0808;              /* number of dynamic mobys */
extern struct Moby *D_L08_003228F0[];   /* dynamic mobys */

void VehicleSection_RegisterDynamicMoby__FP4Moby(struct Moby *moby)
{
    int index = D_L08_001F0808;

    D_L08_001F0808 = index + 1;
    D_L08_003228F0[index] = moby;
}
