/* Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the configuration and the enemy controller slot, then sets up the
 * navigation state it is built on.
 */

struct Moby;
struct Navigate;
struct State;
struct BasicNavigateToPointConfig;

typedef struct HenchbotGoToTargetConfig {
    int unk_00;
    const struct BasicNavigateToPointConfig *navigation;    /* 0x04 */
    int flags;                                              /* 0x08 */
} HenchbotGoToTargetConfig;

typedef struct HenchbotGoToTarget {
    char pad_00[0x20];
    struct Moby *controller;                    /* 0x20 */
    unsigned int slot;                          /* 0x24 */
    const HenchbotGoToTargetConfig *config;     /* 0x28 */
} HenchbotGoToTarget;

extern void Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(HenchbotGoToTarget *self, const struct BasicNavigateToPointConfig *config, struct Navigate *navigate, struct State *next, struct State *failed, int flags);

void Init__18HenchbotGoToTargetPC24HenchbotGoToTargetConfigP8NavigateP5StateT3P4MobyUi(HenchbotGoToTarget *self, const HenchbotGoToTargetConfig *config, struct Navigate *navigate, struct State *next, struct State *failed, struct Moby *controller, unsigned int slot)
{
    self->controller = controller;
    self->slot = slot;
    self->config = config;
    Init__20BasicNavigateToPointPC26BasicNavigateToPointConfigP8NavigateP5StateT314GoToPointFlags(self, config->navigation, navigate, next, failed, config->flags);
}
