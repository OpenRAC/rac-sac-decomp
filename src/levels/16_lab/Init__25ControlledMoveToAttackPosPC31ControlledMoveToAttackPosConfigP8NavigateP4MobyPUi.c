/* Init__25ControlledMoveToAttackPosPC31ControlledMoveToAttackPosConfigP8NavigateP4MobyPUi -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the state, the navigation object, the parameters and the flags
 * in the object's record.
 *
 * Adapted from src/levels/shared/Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

typedef struct HenchbotStuck {
    char pad[0xC];
    void *state;
    void *nav;
    const void *params;
    unsigned int flags;
} HenchbotStuck;

void Init__25ControlledMoveToAttackPosPC31ControlledMoveToAttackPosConfigP8NavigateP4MobyPUi(
    HenchbotStuck *self,
    void *state,
    void *nav,
    const void *params,
    unsigned int flags)
{
    self->state = state;
    self->nav = nav;
    self->params = params;
    self->flags = flags;
}
