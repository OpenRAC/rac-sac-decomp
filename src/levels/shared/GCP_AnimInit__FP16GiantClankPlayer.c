/* GCP_AnimInit__FP16GiantClankPlayer -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs the two animation callbacks on the player's moby sub-record,
 * then resets the animation state.
 */

/* Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_1733D0.c. */

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    void *moby_260; /* 0x260 */
    char pad_264[0xBBC - 0x264];
    int anim_a;
    int anim_b;
    int anim_c;
} GiantClankPlayer;

typedef struct GCP_AnimMobySub {
    char pad_00[0xB0];
    void (*post_anim_cb)(void *); /* 0xB0 */
    void (*modify_joints_cb)(void *); /* 0xB4 */
} GCP_AnimMobySub;

typedef struct GCP_AnimMoby {
    char pad_00[0x48];
    GCP_AnimMobySub *sub_48; /* 0x48 */
} GCP_AnimMoby;

extern void GCP_AnimPostAnimCallback__FP4Moby(void *moby);
extern void GCP_AnimModifyJointsCallback__FP4Moby(void *moby);
extern int MOBY_GetNumMobyAnimations__FPC4Moby(const void *moby);
extern void GCP_AnimReset__FP16GiantClankPlayer(GiantClankPlayer *self);

void GCP_AnimInit__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    GCP_AnimMoby *moby = (GCP_AnimMoby *)self->moby_260;

    moby->sub_48->post_anim_cb = GCP_AnimPostAnimCallback__FP4Moby;
    moby->sub_48->modify_joints_cb = GCP_AnimModifyJointsCallback__FP4Moby;
    MOBY_GetNumMobyAnimations__FPC4Moby(moby);
    GCP_AnimReset__FP16GiantClankPlayer(self);
}
