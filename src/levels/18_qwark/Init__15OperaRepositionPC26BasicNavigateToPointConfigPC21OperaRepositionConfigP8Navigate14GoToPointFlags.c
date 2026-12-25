/* Init__15OperaRepositionPC26BasicNavigateToPointConfigPC21OperaRepositionConfigP8Navigate14GoToPointFlags -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the configuration of the reposition state and sets up the navigation
 * part of it, without a next state.
 */

typedef struct BasicNavigateToPointConfig BasicNavigateToPointConfig;
typedef struct OperaRepositionConfig OperaRepositionConfig;
typedef struct Navigate Navigate;
typedef struct State State;

typedef struct OperaReposition {
    char pad_00[0x20];
    const OperaRepositionConfig *config;    /* 0x20 */
} OperaReposition;

extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
    OperaReposition *self, const BasicNavigateToPointConfig *config, Navigate *navigate, State *next,
    State *failed, int flags);

void Init__15OperaRepositionPC26BasicNavigateToPointConfigPC21OperaRepositionConfigP8Navigate14GoToPointFlags(
    OperaReposition *self, const BasicNavigateToPointConfig *navigateConfig,
    const OperaRepositionConfig *config, Navigate *navigate, int flags)
{
    self->config = config;
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(
        self, navigateConfig, navigate, 0, 0, flags);
}
