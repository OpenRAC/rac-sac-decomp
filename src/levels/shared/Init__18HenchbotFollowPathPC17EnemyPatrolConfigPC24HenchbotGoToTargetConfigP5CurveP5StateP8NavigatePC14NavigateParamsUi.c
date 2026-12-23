/* Init__18HenchbotFollowPathPC17EnemyPatrolConfigPC24HenchbotGoToTargetConfigP5CurveP5StateP8NavigatePC14NavigateParamsUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the patrol settings of the path-following state and sets up the
 * walking state it is built on.
 */

typedef struct HenchbotFollowPath {
    char pad_00[0x2C];
    void *nextState;                    /* 0x2C */
    void *navigate;                     /* 0x30 */
    const void *navigateParams;         /* 0x34 */
    unsigned int flags;                 /* 0x38 */
    const void *patrolConfig;           /* 0x3C */
    void *curve;                        /* 0x40 */
} HenchbotFollowPath;

extern void Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(void *self, const void *config, void *navigate, void *nextState, void *otherState, void *target, unsigned int flags);

void Init__18HenchbotFollowPathPC17EnemyPatrolConfigPC24HenchbotGoToTargetConfigP5CurveP5StateP8NavigatePC14NavigateParamsUi(HenchbotFollowPath *self, const void *patrolConfig, const void *config, void *curve, void *nextState, void *navigate, const void *navigateParams, unsigned int flags)
{
    self->nextState = nextState;
    self->navigate = navigate;
    self->navigateParams = navigateParams;
    self->patrolConfig = patrolConfig;
    self->curve = curve;
    self->flags = flags;
    Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(self, config, navigate, nextState, 0, 0, 0xFF);
}
