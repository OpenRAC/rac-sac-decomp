/* Init__15NinjaGoToTargetP26BasicNavigateToPointConfigP17AlertBehaviorDataP8NavigateP5StateT414GoToPointFlags -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the chase state: keeps the alert data and hands the rest to the common
 * navigation state.
 */

typedef struct State State;
typedef struct Navigate Navigate;
typedef struct BasicNavigateToPointConfig BasicNavigateToPointConfig;
typedef struct AlertBehaviorData AlertBehaviorData;

typedef struct NinjaGoToTarget {
    char pad_00[0x20];
    AlertBehaviorData *behavior;            /* 0x20 */
} NinjaGoToTarget;

extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(NinjaGoToTarget *self, const BasicNavigateToPointConfig *config, Navigate *navigate, State *reachedState, State *failedState, unsigned int flags);

void Init__15NinjaGoToTargetP26BasicNavigateToPointConfigP17AlertBehaviorDataP8NavigateP5StateT414GoToPointFlags(NinjaGoToTarget *self, BasicNavigateToPointConfig *config, AlertBehaviorData *behavior, Navigate *navigate, State *reachedState, State *failedState, unsigned int flags)
{
    self->behavior = behavior;
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(self, config, navigate, reachedState, failedState, flags);
}
