/* CameraHint_Init__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a camera hint and hooks it to its enemy wave. Returns 0
 * when nothing could ever activate the hint.
 */

typedef struct Moby Moby;
typedef struct MobyLink MobyLink;
typedef struct TriggerLink TriggerLink;

typedef struct CameraHintParams {
    Moby *target;                   /* 0x00 */
    Moby *actor;                    /* 0x04 */
    void *startTrigger;             /* 0x08 */
    void *endTrigger;               /* 0x0C */
    Moby *wave;                     /* 0x10 */
    void *resetTrigger;             /* 0x14 */
    char pad_18[4];
    signed char actorMode;          /* 0x1C */
    char pad_1D;
    unsigned char drawDistance;     /* 0x1E */
    char pad_1F[5];
    unsigned char unk_24;           /* 0x24 */
} CameraHintParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CameraHintParams *params;       /* 0x54 */
    char pad_58[0x1E];
    unsigned char drawDistance;     /* 0x76 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void CameraHint_ActivateHint__FP4Moby(Moby *self);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *listener, void (*callback)(Moby *));

int CameraHint_Init__FP4Moby(Moby *self)
{
    CameraHintParams *params = self->params;

    MOBY_InitMobyLink__FP8MobyLinkb((MobyLink *)&params->actor, 0);
    if (!MOBY_InitMobyLink__FP8MobyLinkb((MobyLink *)&params->target, 0)) {
        params->target = self;
    }
    if (MOBY_InitMobyLink__FP8MobyLinkb((MobyLink *)&params->wave, 0)) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave, self, CameraHint_ActivateHint__FP4Moby);
    }
    MOBY_InitTriggerLink__FP11TriggerLink((TriggerLink *)&params->startTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink((TriggerLink *)&params->endTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink((TriggerLink *)&params->resetTrigger);
    self->drawDistance = params->drawDistance;
    if (params->startTrigger == 0 && params->wave == 0 && params->actorMode == -1 && params->unk_24 == 0) {
        return 0;
    }
    if (params->unk_24 != 0 && params->actor == 0) {
        return 0;
    }
    self->mode = 0;
    return 1;
}
