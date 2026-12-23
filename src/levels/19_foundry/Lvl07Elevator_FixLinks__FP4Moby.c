/* Lvl07Elevator_FixLinks__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the curve, trigger, moby and tie links in the parameters of the
 * elevator.
 */

typedef struct CurveLink {
    int curve;
} CurveLink;

typedef struct TriggerLink {
    int trigger;
} TriggerLink;

typedef struct MobyLink {
    int moby;
} MobyLink;

typedef struct TieLink {
    int tie;
} TieLink;

typedef struct ElevatorParams {
    TriggerLink triggers[2];                /* 0x00 */
    MobyLink field_08[2];                   /* 0x08 */
    CurveLink path;                         /* 0x10 */
    MobyLink field_14[2];                   /* 0x14 */
    MobyLink field_1C;                      /* 0x1C */
    TieLink ties[4];                        /* 0x20 */
    TriggerLink field_30;                   /* 0x30 */
} ElevatorParams;

typedef struct Moby {
    char pad_00[0x54];
    ElevatorParams *params;                 /* 0x54 */
} Moby;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);

void Lvl07Elevator_FixLinks__FP4Moby(Moby *self)
{
    ElevatorParams *params = self->params;
    unsigned int i;
    unsigned int j;

    MOBY_InitCurveLink__FP9CurveLink(&params->path);
    for (i = 0; i < 2; i++) {
        MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[i]);
        MOBY_InitMobyLink__FP8MobyLinkb(&params->field_08[i], 0);
        MOBY_InitMobyLink__FP8MobyLinkb(&params->field_14[i], 0);
    }
    MOBY_InitTriggerLink__FP11TriggerLink(&params->field_30);
    for (j = 0; j < 4; j++) {
        MOBY_InitTieLink__FP7TieLink(&params->ties[j]);
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->field_1C, 0);
}
