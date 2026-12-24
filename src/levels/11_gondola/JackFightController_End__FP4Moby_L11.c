/* JackFightController_End__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the fight with Jack: requests the end movie, destroys the controller and allows
 * the map again.
 */

struct Moby;
struct AglMovie;

extern void JackFightController_FinishedEndMovieCallback__FPv(void *data);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int loop,
                                                          void (*done)(void *), void *data,
                                                          int priority, int skippable);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void SCRNMAP_EnableMapView__Fb(int enable);

void JackFightController_End__FP4Moby(struct Moby *self)
{
    VID_MovieRequest__FUibPFPv_vPviT1(4, 1, JackFightController_FinishedEndMovieCallback__FPv, 0, 0, 1);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    SCRNMAP_EnableMapView__Fb(1);
}
