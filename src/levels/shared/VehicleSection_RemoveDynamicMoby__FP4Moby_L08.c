/* VehicleSection_RemoveDynamicMoby__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a moby out of the list of dynamic mobys; the last entry fills its place.
 */

struct Moby;

extern int D_L08_001F0808;              /* number of dynamic mobys */
extern struct Moby *D_L08_003228F0[];   /* dynamic mobys */

static __inline__ struct Moby **GetDynamicMoby(int index)
{
    return &D_L08_003228F0[index];
}

void VehicleSection_RemoveDynamicMoby__FP4Moby(struct Moby *moby)
{
    int i;

    for (i = 0; i < D_L08_001F0808; i++) {
        if (*GetDynamicMoby(i) == moby) {
            *GetDynamicMoby(i) = *GetDynamicMoby(--D_L08_001F0808);
            return;
        }
    }
}
