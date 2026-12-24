/* EnemyController_StartChase__FP4MobyUi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks an enemy as chasing, lets it attack while there are fewer chasers
 * than the controller allows, and has the attackers chosen again.
 */

typedef struct EnemyControllerEntry {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A: 1 chasing, 2 attacking */
    float field_1C;                 /* 0x1C */
} EnemyControllerEntry;

typedef struct EnemyControllerContent {
    EnemyControllerEntry entries[12];   /* 0x000 */
    char pad_180[0x14];
    unsigned char numChasing;       /* 0x194 */
} EnemyControllerContent;

typedef struct EnemyControllerPvars {
    char pad_00[0x25];
    unsigned char maxAttackers;     /* 0x25 */
} EnemyControllerPvars;

typedef struct Moby {
    char pad_00[0x54];
    EnemyControllerPvars *params;   /* 0x54 */
    EnemyControllerContent *state;  /* 0x58 */
} Moby;

extern void EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvars(EnemyControllerContent *content, EnemyControllerPvars *params);

void EnemyController_StartChase__FP4MobyUi(Moby *self, unsigned int index)
{
    EnemyControllerPvars *params = self->params;
    EnemyControllerContent *state = self->state;
    EnemyControllerEntry *entry = &state->entries[index];
    if (!(entry->flags & 1)) {
        entry->flags |= 1;
        state->numChasing++;
        if (state->numChasing <= params->maxAttackers)
            entry->flags |= 2;
        EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvars(state, params);
        entry->field_1C = 0.0f;
    }
}
