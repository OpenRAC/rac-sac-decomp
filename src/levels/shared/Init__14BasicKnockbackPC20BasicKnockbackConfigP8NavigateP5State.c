/* Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the knockback to its configuration, navigation and next state and
 * resets its running values.
 */

struct Navigate;
struct State;

typedef struct BasicKnockbackConfig {
    char pad_00[0x18];
    float unk_18;            /* 0x18 */
} BasicKnockbackConfig;

typedef struct BasicKnockback {
    char pad_00[0xC];
    const BasicKnockbackConfig *config;  /* 0x0C */
    char pad_10[0x20];
    struct Navigate *nav;                /* 0x30 */
    float unk_34;                        /* 0x34 */
    struct State *next;                  /* 0x38 */
    int unk_3C;                          /* 0x3C */
    unsigned int startFrame;             /* 0x40 */
    unsigned char unk_44;                /* 0x44 */
} BasicKnockback;

typedef struct FrameCounter {
    unsigned int value;
} FrameCounter;

extern FrameCounter g_frameCount;

void Init__14BasicKnockbackPC20BasicKnockbackConfigP8NavigateP5State(BasicKnockback *self, const BasicKnockbackConfig *config, struct Navigate *nav, struct State *next)
{
    self->config = config;
    self->unk_3C = 0;
    self->startFrame = g_frameCount.value;
    self->unk_44 = 1;
    self->nav = nav;
    self->unk_34 = config->unk_18;
    self->next = next;
}
