/* Init__27StaticMidge_IdlePersonalityPC15AlertIdleConfigP17AlertBehaviorDatafUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the chance to activate and sets up the plain alert idle state with the rest.
 */

typedef struct AlertIdleConfig AlertIdleConfig;
typedef struct AlertBehaviorData AlertBehaviorData;

typedef struct StaticMidge_IdlePersonality {
    char pad_00[0x18];
    float chance;                   /* 0x18 */
} StaticMidge_IdlePersonality;

extern void Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(StaticMidge_IdlePersonality *self, const AlertIdleConfig *config, AlertBehaviorData *data, unsigned int level);

void Init__27StaticMidge_IdlePersonalityPC15AlertIdleConfigP17AlertBehaviorDatafUi(StaticMidge_IdlePersonality *self, const AlertIdleConfig *config, AlertBehaviorData *data, float chance, unsigned int level)
{
    self->chance = chance;
    Init__9AlertIdlePC15AlertIdleConfigP17AlertBehaviorDataUi(self, config, data, level);
}
