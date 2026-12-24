/* Lvl04GondolaChaseCtrl_FixLinks__FP4Moby -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby, curve and trigger links of the chase controller.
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
    Moby *unk_00;
    Moby *unk_04;
    Moby *unk_08;
    Moby *group;              /* 0x0C */
    void *curves[5];          /* 0x10 */
    Moby *unk_24;
    void *endCurves[2];       /* 0x28 */
    Moby *unk_30;
    Moby *unk_34;
    Moby *unk_38;
    Moby *unk_3C;
    Moby *unk_40;
    Moby *simpleGondolaCtrl;  /* 0x44 */
    Moby *endGroup;           /* 0x48 */
    Moby *unk_4C;
    Moby *unk_50;
    void *trigger;            /* 0x54 */
    Moby *unk_58;
    Moby *carSpawner;         /* 0x5C */
} ChaseCtrlParams;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(void *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *link);

#define INIT_END_LINKS(params) \
    do { \
        for (i = 0; i < 2; i++) { \
            MOBY_InitCurveLink__FP9CurveLink(&(params)->endCurves[i]); \
        } \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->unk_38, 0); \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->unk_3C, 0); \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->unk_50, 0); \
        MOBY_InitTriggerLink__FP11TriggerLink(&(params)->trigger); \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->unk_40, 0); \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->simpleGondolaCtrl, 0); \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->endGroup, 0); \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->unk_4C, 0); \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->unk_58, 0); \
        MOBY_InitMobyLink__FP8MobyLinkb(&(params)->carSpawner, 0); \
    } while (0)

void Lvl04GondolaChaseCtrl_FixLinks__FP4Moby(Moby *self)
{
    ChaseCtrlParams *params = (ChaseCtrlParams *)self->params;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_00, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_04, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_30, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_34, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_08, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->group, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_24, 0);
    for (i = 0; i < 5; i++) {
        MOBY_InitCurveLink__FP9CurveLink(&params->curves[i]);
    }
    INIT_END_LINKS(params);
}
