/* ANIM_SnapTo__FP10ANIM_MixerP13ANIM_Instancef -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes an instance the mixer's current one at once, without a blend, and starts
 * it at the given time. The current instance and the cleared previous one are
 * both stored twice.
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

typedef struct ANIM_Mixer {
    int unk_00;                 /* 0x00 */
    ANIM_Instance *current;     /* 0x04 */
    ANIM_Instance *previous;    /* 0x08 */
    int unk_0C;                 /* 0x0C */
    float unk_10;               /* 0x10 */
    unsigned char unk_14;       /* 0x14 */
    unsigned char unk_15;       /* 0x15 */
    unsigned char manipulatorCount; /* 0x16 */
    unsigned char unk_17;       /* 0x17 */
    short unk_18;               /* 0x18 */
    int unk_1C;                 /* 0x1C */
    struct ANIM_Manipulator *manipulators[10]; /* 0x20 */
} ANIM_Mixer;

extern void ANIM_EventSeek__FP13ANIM_Instance(ANIM_Instance *instance);

void ANIM_SnapTo__FP10ANIM_MixerP13ANIM_Instancef(ANIM_Mixer *mixer,
    ANIM_Instance *instance, float time)
{
    mixer->current = instance;
    mixer->previous = 0;
    instance->flags &= ~1;
    mixer->current = instance;
    instance->unk_1D = 0;
    mixer->current->unk_18 = 1;
    mixer->current->time = time;
    mixer->unk_18 = 0;
    mixer->previous = 0;
    ANIM_EventSeek__FP13ANIM_Instance(instance);
}
