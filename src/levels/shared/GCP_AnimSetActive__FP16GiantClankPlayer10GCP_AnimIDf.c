/* GCP_AnimSetActive__FP16GiantClankPlayer10GCP_AnimIDf -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Snaps the player's moby to an animation, records the animation index and
 * copies that table entry's pose, value and rate into the moby pose and the
 * player.
 *
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_173028.c.
 */
typedef struct AnimEntry {
    float pose;
    int value;
    float rate;
    int pad_0C;
} AnimEntry;

typedef struct AnimOwner {
    char pad_00[0x48];
    float *pose;
} AnimOwner;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    AnimOwner *moby;
    char pad_264[0xBBC - 0x264];
    int anim_index;  /* 0xBBC */
    int anim_value;  /* 0xBC0 */
    float anim_rate; /* 0xBC4 */
} GiantClankPlayer;

extern const AnimEntry D_L05_00238370[];
extern void MOBY_SnapMobyAnim__FP4MobyUif(AnimOwner *moby, unsigned int anim, float t);

void GCP_AnimSetActive__FP16GiantClankPlayer10GCP_AnimIDf(GiantClankPlayer *self, int anim, float t)
{
    MOBY_SnapMobyAnim__FP4MobyUif(self->moby, anim, t);
    self->anim_index = anim;
    self->moby->pose[4] = D_L05_00238370[anim].pose;
    self->anim_value = D_L05_00238370[anim].value;
    self->anim_rate = D_L05_00238370[anim].rate;
}
