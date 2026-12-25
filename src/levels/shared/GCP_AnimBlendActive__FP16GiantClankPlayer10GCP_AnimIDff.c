/* GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends giant Clank over to an animation and notes the animation's index, speed and length
 * from the animation table.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_173028.c.
 */

typedef struct AnimEntry {
    float pose;                             /* 0x00 */
    int value;                              /* 0x04 */
    float rate;                             /* 0x08 */
    int pad_0C;
} AnimEntry;

typedef struct AnimOwner {
    char pad_00[0x48];
    float *pose;                            /* 0x48 */
} AnimOwner;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    AnimOwner *moby;                        /* 0x260 */
    char pad_264[0xBBC - 0x264];
    int anim_index;                         /* 0xBBC */
    int anim_value;                         /* 0xBC0 */
    float anim_rate;                        /* 0xBC4 */
} GiantClankPlayer;

extern const AnimEntry D_L05_00238370[];
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(AnimOwner *moby, unsigned int anim, float blendTime, int a, int b, float t);

void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *self, int anim, float t, float blendTime)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, anim, blendTime, 0, 1, t);
    self->anim_index = anim;
    self->moby->pose[4] = D_L05_00238370[anim].pose;
    self->anim_value = D_L05_00238370[anim].value;
    self->anim_rate = D_L05_00238370[anim].rate;
}
