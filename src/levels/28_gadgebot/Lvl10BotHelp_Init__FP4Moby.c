/* Lvl10BotHelp_Init__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the two triggers and the bot link of the gadgebot help object.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct BotHelpParams {
    TriggerLink unk_00;             /* 0x00 */
    TriggerLink trigger;            /* 0x04 */
    MobyLink bot;                   /* 0x08 */
} BotHelpParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    BotHelpParams *params;          /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int Lvl10BotHelp_Init__FP4Moby(Moby *self)
{
    BotHelpParams *params = self->params;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_00))
        return 0;
    if (MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger)
        && MOBY_InitMobyLink__FP8MobyLinkb(&params->bot, 0)) {
        self->mode = 0;
        return 1;
    }
    return 0;
}
