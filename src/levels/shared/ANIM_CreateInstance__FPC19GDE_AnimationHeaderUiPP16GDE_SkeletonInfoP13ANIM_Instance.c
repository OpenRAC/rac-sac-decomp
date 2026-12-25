/* ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares an animation instance, when one is given, for a skeleton with the
 * given flags and no animation. The animation header is not used.
 */

typedef struct ANIM_Instance {
    void *animation;            /* 0x00 */
    struct GDE_SkeletonInfo **skeleton; /* 0x04 */
    float time;                 /* 0x08 */
    int unk_0C;                 /* 0x0C */
    char pad_10[0x8];
    int unk_18;                 /* 0x18 */
    unsigned char flags;        /* 0x1C */
    unsigned char unk_1D;       /* 0x1D */
} ANIM_Instance;

void ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(
    const struct GDE_AnimationHeader *header, unsigned int flags,
    struct GDE_SkeletonInfo **skeleton, ANIM_Instance *instance)
{
    if (instance != 0) {
        instance->skeleton = skeleton;
        instance->unk_1D = 0xFF;
        instance->flags = flags;
        instance->time = 0.0f;
        instance->unk_0C = 0;
        instance->animation = 0;
    }
}
