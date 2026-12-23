/* VOTrigger_PlayFromEnemyWave__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Called when the linked enemy wave is over: plays the line of the trigger and
 * removes the trigger.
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
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void PlayLine(const VOLine *line)
{
    HUDHELP_showHelp__FPCciUibT3(line->text, line->id, line->flags, line->unk_0C != 0, line->unk_0D != 0);
}

void VOTrigger_PlayFromEnemyWave__FP4Moby(Moby *moby)
{
    PlayLine(&D_L20_00206F70[moby->params->line]);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
