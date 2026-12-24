/* EnemyController_Init__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the trigger links of an enemy controller and fades it in at once
 * when it has no main trigger. Returns 1 when the controller is ready.
 */

typedef struct TriggerLink {
    int trigger;                    /* 0x0 */
} TriggerLink;

typedef struct EnemyControllerPvars {
    TriggerLink triggers[3];        /* 0x00 */
    TriggerLink link_0C;            /* 0x0C */
    char pad_10[0x14];
    unsigned char field_24;         /* 0x24 */
} EnemyControllerPvars;

typedef struct EnemyControllerContent {
    char pad_000[0x18C];
    int field_18C;                  /* 0x18C */
} EnemyControllerContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    EnemyControllerPvars *params;   /* 0x54 */
    EnemyControllerContent *state;  /* 0x58 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void EnemyController_GoToFadedIn__FP4Moby(Moby *self);

int EnemyController_Init__FP4Moby(Moby *self)
{
    if (self->mode == 0) {
        EnemyControllerPvars *params = self->params;
        EnemyControllerContent *state = self->state;

        if (MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[0]) == 0) {
            if (params->field_24 != 0)
                return 0;
            EnemyController_GoToFadedIn__FP4Moby(self);
        }
        MOBY_InitTriggerLink__FP11TriggerLink(&params->link_0C);
        MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[1]);
        MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[2]);
        state->field_18C = 0;
        return 1;
    }
    return 0;
}
