/* Jack_FixLinks__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of Jack to his curve, triggers and other objects, and registers the
 * firecracker that he throws. The results of the link calls are not used.
 */

typedef struct CurveLink {
    int curve;                                  /* 0x0 */
} CurveLink;

typedef struct TriggerLink {
    int trigger;                                /* 0x0 */
} TriggerLink;

typedef struct MobyLink {
    struct Moby *moby;                          /* 0x0 */
} MobyLink;

typedef struct JackParams {
    CurveLink curve;                            /* 0x00 */
    TriggerLink unk_04;                         /* 0x04 */
    MobyLink unk_08;                            /* 0x08 */
    MobyLink unk_0C;                            /* 0x0C */
    MobyLink pathNodes[4];                      /* 0x10 */
    TriggerLink unk_20[4];                      /* 0x20 */
    MobyLink unk_30;                            /* 0x30 */
} JackParams;

typedef struct Moby {
    char pad_00[0x54];
    JackParams *params;                         /* 0x54 */
} Moby;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

void Jack_FixLinks__FP4Moby(Moby *self)
{
    JackParams *params = self->params;
    unsigned int i;

    MOBY_InitCurveLink__FP9CurveLink(&params->curve);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_04);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_08, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_30, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_0C, 0);
    for (i = 0; i < 4; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->pathNodes[i], 0);
        MOBY_InitTriggerLink__FP11TriggerLink(&params->unk_20[i]);
    }
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(30);
}
