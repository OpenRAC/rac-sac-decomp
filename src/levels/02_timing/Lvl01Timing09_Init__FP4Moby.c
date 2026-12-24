/* Lvl01Timing09_Init__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the last timing section, resets its state and raises two
 * level flags for the progress bits that are not set yet.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct Timing09Params {
    MobyLink previousController; /* 0x00 */
    MobyLink controller; /* 0x04 */
    MobyLink trigger; /* 0x08 */
    MobyLink obsolete[3]; /* 0x0C */
} Timing09Params;

typedef struct Timing09State {
    float delay; /* 0x00 */
} Timing09State;

typedef struct Moby {
    char pad_00[0x54];
    Timing09Params *params; /* 0x54 */
    Timing09State *state; /* 0x58 */
} Moby;

extern unsigned char D_L02_002B6A2C;
extern unsigned char D_L02_002B6A2D;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

int Lvl01Timing09_Init__FP4Moby(Moby *self)
{
    Timing09Params *params = self->params;
    Timing09State *state = self->state;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->previousController, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->controller, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->trigger, 0);
    for (i = 0; i < 3; i++)
        MOBY_InitMobyLink__FP8MobyLinkb(&params->obsolete[i], 0);
    state->delay = 0.0f;
    if (!GLOBAL_GetFlagBit__FUiUc(0x18, 2))
        D_L02_002B6A2C = 1;
    if (!GLOBAL_GetFlagBit__FUiUc(0x18, 3))
        D_L02_002B6A2D = 1;
    return 1;
}
