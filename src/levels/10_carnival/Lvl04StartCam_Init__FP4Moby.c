/* Lvl04StartCam_Init__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the opening camera unless the guard segment is already complete, in which
 * case the moby is not kept.
 */

struct Moby;

extern int Jack_IsGuardSegmentComplete__Fv(void);
extern void Lvl04StartCam_Activate__Fv(void);

int Lvl04StartCam_Init__FP4Moby(struct Moby *self)
{
    if (Jack_IsGuardSegmentComplete__Fv()) {
        return 0;
    }
    Lvl04StartCam_Activate__Fv();
    return 1;
}
