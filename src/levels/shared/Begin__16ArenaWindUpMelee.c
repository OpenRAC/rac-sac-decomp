/* Begin__16ArenaWindUpMelee -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the wind-up attack: clears the attack timer and plays the first animation
 * the attack has, entering the matching phase.
 */

typedef struct AnimData AnimData;

typedef struct WindUpData {
    float time;                 /* 0x00 */
    unsigned char phase;        /* 0x04 */
} WindUpData;

typedef struct WindUpConfig {
    const AnimData *startAnim;  /* 0x00 */
    const AnimData *windUpAnim; /* 0x04 */
    char pad_08[0x08];          /* 0x08 */
    const AnimData *attackAnim; /* 0x10 */
} WindUpConfig;

typedef struct StateMachine {
    char pad_00[0x0C];          /* 0x00 */
    WindUpData *data;           /* 0x0C */
} StateMachine;

typedef struct ArenaWindUpMelee {
    char pad_00[0x04];          /* 0x00 */
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x08];          /* 0x08 */
    const WindUpConfig *config; /* 0x10 */
} ArenaWindUpMelee;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaWindUpMelee *self, const AnimData *anim, int restart, int loop, float time);

void Begin__16ArenaWindUpMelee(ArenaWindUpMelee *self)
{
    WindUpData *data = self->machine->data;
    const WindUpConfig *config;

    data->time = 0.0f;
    config = self->config;
    if (config->startAnim != 0) {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, config->startAnim, 0, 1, data->time);
        data->phase = 0;
    } else if (config->windUpAnim != 0) {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, config->windUpAnim, 0, 1, data->time);
        data->phase = 1;
    } else {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, config->attackAnim, 0, 1, data->time);
        data->phase = 2;
    }
}
