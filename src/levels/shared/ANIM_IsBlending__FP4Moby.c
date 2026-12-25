/* ANIM_IsBlending__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the time kept in the moby's blend data is still below 0.08; a
 * moby without this data is not blending.
 */

typedef struct Blend {
    char pad_00[0x38];
    float time;                 /* 0x38 */
} Blend;

typedef struct Sub {
    char pad_00[0xBC];
    Blend *blend;               /* 0xBC */
} Sub;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                   /* 0x48 */
} Moby;

int ANIM_IsBlending__FP4Moby(Moby *moby)
{
    if (moby == 0 || moby->sub == 0 || moby->sub->blend == 0)
        return 0;
    return moby->sub->blend->time < 0.08f;
}
