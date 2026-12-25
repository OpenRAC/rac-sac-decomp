/* ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a secondary animation for the given bone and clears the moby's current
 * secondary animation.
 */

typedef struct ANIM_Secondary {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    signed char unk_08;         /* 0x08 */
    unsigned char unk_09;       /* 0x09 */
    unsigned char unk_0A;       /* 0x0A */
    float unk_0C;               /* 0x0C */
    unsigned char bone;         /* 0x10 */
} ANIM_Secondary;

typedef struct Sub {
    char pad_00[0xC0];
    ANIM_Secondary *secondary;  /* 0xC0 */
} Sub;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                   /* 0x48 */
} Moby;

void ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(Moby *moby,
    ANIM_Secondary *secondary, unsigned int bone)
{
    secondary->bone = bone;
    secondary->unk_08 = -1;
    secondary->unk_0C = 1.0f;
    secondary->unk_04 = 0;
    secondary->unk_0A = 0;
    secondary->unk_09 = 0;
    secondary->unk_00 = 0;
    moby->sub->secondary = 0;
}
