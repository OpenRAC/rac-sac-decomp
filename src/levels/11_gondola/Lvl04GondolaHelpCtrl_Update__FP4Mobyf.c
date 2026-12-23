/* Lvl04GondolaHelpCtrl_Update__FP4Mobyf -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the gondola exit and jump-off help when the player enters their triggers,
 * and removes itself once both were shown.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    void *exitTrigger;        /* 0x00 */
    void *jumpTrigger;        /* 0x04 */
    unsigned char exitShown;  /* 0x08 */
    unsigned char jumpShown;  /* 0x09 */
} HelpCtrlParams;

extern Moby *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

void Lvl04GondolaHelpCtrl_Update__FP4Mobyf(Moby *self, float dt)
{
    HelpCtrlParams *params = (HelpCtrlParams *)self->params;
    VEC3 *pos = &g_pActivePlayer->pos;

    if (!params->exitShown && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exitTrigger, pos)) {
        SHOW_HELP("ht_rio_gondola_exit", -56);
        params->exitShown = 1;
    }
    if (!params->jumpShown && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->jumpTrigger, pos)) {
        SHOW_HELP("ht_rio_jumpoff", -57);
        params->jumpShown = 1;
    }
    if (params->jumpShown && params->exitShown) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
