/* Lvl01TimingController_Init__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the timing controller: inits the two mobys links of the
 * object, and when the second one succeeds, records the object in a module
 * global and resets the flare cluster with the module config. Returns 1 on
 * success, 0 otherwise.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/CardWeaponEvent_Init__FP4Moby.c.
 */

struct MobyLink;
struct FLARE_Cluster;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(struct FLARE_Cluster *cluster, const void *config, int count);
extern struct Moby *D_L02_002120D0;
extern char D_L02_00347FD0;

struct Lvl01TCMoby {
    unsigned char pad_00[0x54];
    unsigned char *links;       /* 0x54 */
    struct FLARE_Cluster *cluster; /* 0x58 */
};

int Lvl01TimingController_Init__FP4Moby(struct Lvl01TCMoby *moby)
{
    unsigned char *links;
    struct FLARE_Cluster *cluster;

    links = moby->links;
    cluster = moby->cluster;
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 4), 0) == 0) {
        return 0;
    }
    D_L02_002120D0 = (struct Moby *)moby;
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(cluster, &D_L02_00347FD0, 2);
    return 1;
}
