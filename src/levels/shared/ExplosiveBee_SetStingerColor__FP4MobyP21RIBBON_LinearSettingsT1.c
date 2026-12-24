/* ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the ribbons of a bee new settings, the second one its own when there are any,
 * and takes the two colours of the bee from the first, the end colour with a minimum
 * opacity.
 */

typedef struct RIBBON_LinearSettings {
    char pad_00[0xC];
    unsigned int startColor;        /* 0x0C */
    unsigned int endColor;          /* 0x10 */
    char pad_14[0x14];
} RIBBON_LinearSettings;

typedef struct RIBBON_LinearGroup {
    char pad_00[0x14];
    const RIBBON_LinearSettings *settings; /* 0x14 */
    char pad_18[4];
} RIBBON_LinearGroup;

typedef struct BeeState {
    char pad_00[0x40];
    unsigned int startColor;        /* 0x40 */
    unsigned int endColor;          /* 0x44 */
    char pad_48[0x20];
    RIBBON_LinearGroup ribbons[2];  /* 0x68 */
} BeeState;

typedef struct Moby {
    char pad_00[0x58];
    BeeState *state;                /* 0x58 */
} Moby;

static __inline__ const unsigned int *Max(const unsigned int *a, const unsigned int *b)
{
    return *a > *b ? a : b;
}

static __inline__ unsigned int WithMinAlpha(unsigned int color)
{
    unsigned int alpha = color >> 24;
    unsigned int min = 0x66;

    return (color & 0xFFFFFF) | (*Max(&alpha, &min) << 24);
}

void ExplosiveBee_SetStingerColor__FP4MobyP21RIBBON_LinearSettingsT1(Moby *self, RIBBON_LinearSettings *settings,
                                                                     RIBBON_LinearSettings *second)
{
    BeeState *state = self->state;

    state->ribbons[0].settings = settings;
    if (second != 0)
        state->ribbons[1].settings = second;
    else
        state->ribbons[1].settings = settings;
    state->startColor = settings->startColor;
    state->endColor = WithMinAlpha(settings->endColor);
}
