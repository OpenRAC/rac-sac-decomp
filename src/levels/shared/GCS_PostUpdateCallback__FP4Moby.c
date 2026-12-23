/* GCS_PostUpdateCallback__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the second half of the giant Clank frame: world, ship, camera, tests,
 * particles, pickups and finally the rewards.
 */

typedef struct Moby Moby;

extern void GCSWORLD_PostUpdate__Fv(void);
extern void GCSHIP_PostUpdate__Fv(void);
extern void GCS_CAM_Update__Fv(void);
extern void GCS_TestUpdate__Fv(void);
extern void GCSPAR_PostUpdate__Fv(void);
extern void GCSPICKUP_PostUpdate__Fv(void);
extern void GCS_CommitRewards__Fv(void);

void GCS_PostUpdateCallback__FP4Moby(Moby *moby)
{
    GCSWORLD_PostUpdate__Fv();
    GCSHIP_PostUpdate__Fv();
    GCS_CAM_Update__Fv();
    GCS_TestUpdate__Fv();
    GCSPAR_PostUpdate__Fv();
    GCSPICKUP_PostUpdate__Fv();
    GCS_CommitRewards__Fv();
}
