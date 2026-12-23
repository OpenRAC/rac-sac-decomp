/* VOTrigger_Init__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a voice-over trigger, registers it with its enemy wave when
 * it has one, and lets its line be played again.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    struct VOTriggerParams *params;         /* 0x54 */
    char pad_58[0x18];
    float timer;                            /* 0x70 */
} Moby;

typedef struct TriggerLink {
    struct Trigger *trigger;
} TriggerLink;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct VOTriggerParams {
    unsigned int line;                      /* 0x00 */
    TriggerLink trigger;                    /* 0x04 */
    float delay;                            /* 0x08 */
    MobyLink wave;                          /* 0x0C */
} VOTriggerParams;

/* One spoken line: the arguments of its help message. */
typedef struct VOLine {
    const char *text;                       /* 0x00 */
    int id;                                 /* 0x04 */
    unsigned int flags;                     /* 0x08 */
    unsigned char unk_0C;                   /* 0x0C */
    unsigned char unk_0D;                   /* 0x0D */
} VOLine;

extern VOLine D_L20_00206F70[];
extern int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*done)(Moby *));
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void VOTrigger_PlayFromEnemyWave__FP4Moby(Moby *moby);

int VOTrigger_Init__FP4Moby(Moby *moby)
{
    VOTriggerParams *params = moby->params;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger)) {
        return 0;
    }
    if (params->line >= 14) {
        return 0;
    }
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, moby, VOTrigger_PlayFromEnemyWave__FP4Moby);
    }
    HUDHELP_ForgetHelpWasShown__Fi(D_L20_00206F70[params->line].id);
    return 1;
}
