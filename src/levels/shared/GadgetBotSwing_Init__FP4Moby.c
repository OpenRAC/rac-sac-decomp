/* GadgetBotSwing_Init__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a swing point, picks its colour and puts it in the first
 * frame of its idle animation. Fails when the trigger is missing.
 * The results of the two moby link calls and of the evaluation are not used.
 */

typedef struct TriggerLink { int trigger; } TriggerLink;
typedef struct MobyLink { int moby; } MobyLink;
struct ApeAnimCompositor;

typedef struct SwingParams {
    TriggerLink trigger;            /* 0x00 */
    MobyLink unk_04;
    int unk_08;
    MobyLink unk_0C;
    unsigned char isRed;            /* 0x10 */
} SwingParams;

typedef struct MobyAnim {
    struct ApeAnimCompositor *compositor;   /* 0x00 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    SwingParams *params;            /* 0x54 */
    char pad_58[0x14];
    unsigned int color;             /* 0x6C */
} Moby;

extern int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);
extern float Evaluate__17ApeAnimCompositorfb(struct ApeAnimCompositor *self, float time, int force);

int GadgetBotSwing_Init__FP4Moby(Moby *moby)
{
    SwingParams *params = moby->params;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger))
        return 0;
    if (params->isRed)
        moby->color = 0xFF0000FF;
    else
        moby->color = 0xFF00FF00;
    params->unk_08 = 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_04, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_0C, 0);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    Evaluate__17ApeAnimCompositorfb(moby->anim->compositor, 0.0f, 1);
    return 1;
}
