/* Init__18StaticMidge_StaticPC24StaticMidge_StaticConfigP11ChaseActionP14AlertStateData -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the three arguments, clears the timer and forgets the shock bolts.
 */

typedef struct StaticMidge_StaticConfig StaticMidge_StaticConfig;
typedef struct ChaseAction ChaseAction;
typedef struct AlertStateData AlertStateData;

typedef struct StaticMidge_Static {
    char pad_00[0xC];
    const StaticMidge_StaticConfig *config; /* 0x0C */
    char pad_10[4];
    AlertStateData *alert;          /* 0x14 */
    ChaseAction *action;            /* 0x18 */
    char pad_1C[0xC];
    unsigned int bolts[3];          /* 0x28 */
    float timer;                    /* 0x34 */
} StaticMidge_Static;

void Init__18StaticMidge_StaticPC24StaticMidge_StaticConfigP11ChaseActionP14AlertStateData(StaticMidge_Static *self, const StaticMidge_StaticConfig *config, ChaseAction *action, AlertStateData *alert)
{
    unsigned int i;

    self->config = config;
    self->action = action;
    self->alert = alert;
    self->timer = 0.0f;
    for (i = 0; i < 3; i++) {
        self->bolts[i] = 0;
    }
}
