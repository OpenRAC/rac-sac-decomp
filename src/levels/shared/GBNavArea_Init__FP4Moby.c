/* GBNavArea_Init__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the two trigger links of a gadget bot navigation area and looks up its
 * own navigation mesh and the one of the gadget bot controller.
 */

typedef struct TriggerLink {
    int trigger;                            /* 0x00 */
} TriggerLink;

typedef struct GBNavAreaParams {
    unsigned int meshSignature;             /* 0x00 */
    TriggerLink enter;                      /* 0x04 */
    TriggerLink exit;                       /* 0x08 */
} GBNavAreaParams;

typedef struct GBNavAreaState {
    int meshId;                             /* 0x00 */
    int controllerMeshId;                   /* 0x04 */
    int unk_08;                             /* 0x08 */
} GBNavAreaState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    GBNavAreaParams *params;                /* 0x54 */
    GBNavAreaState *state;                  /* 0x58 */
} Moby;

typedef struct GadgetBotControllerParams {
    int unk_00;                             /* 0x00 */
    unsigned int meshSignature;             /* 0x04 */
} GadgetBotControllerParams;

typedef struct GadgetBotController {
    char pad_00[0x54];
    GadgetBotControllerParams *params;      /* 0x54 */
} GadgetBotController;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int NAVMESH_GetMeshIdFromSignature__FUi(unsigned int signature);
extern GadgetBotController *GadgetBotController_GetInstance__Fv(void);

int GBNavArea_Init__FP4Moby(Moby *self)
{
    GBNavAreaParams *params = self->params;
    GBNavAreaState *state = self->state;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->enter)) {
        return 0;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->exit)) {
        return 0;
    }
    state->meshId = NAVMESH_GetMeshIdFromSignature__FUi(params->meshSignature);
    state->unk_08 = 0;
    state->controllerMeshId = NAVMESH_GetMeshIdFromSignature__FUi(GadgetBotController_GetInstance__Fv()->params->meshSignature);
    self->phase = 0;
    return 1;
}
