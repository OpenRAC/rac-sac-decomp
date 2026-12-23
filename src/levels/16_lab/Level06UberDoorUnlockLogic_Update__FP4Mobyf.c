/* Level06UberDoorUnlockLogic_Update__FP4Mobyf -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the door locked while the player is engaged or one of the linked mobys
 * still holds it, and colours the two door lights red or green to match.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct UberDoorUnlockLogicParams {
    Moby *blocker;                  /* 0x00 */
    Moby *lock;                     /* 0x04 */
    Moby *target;                   /* 0x08 */
    unsigned char targetMode;       /* 0x0C */
    unsigned char targetMustBeGone; /* 0x0D */
    unsigned char alwaysLocked;     /* 0x0E */
    Moby *lights[2];                /* 0x10 */
} UberDoorUnlockLogicParams;

extern int Alert_IsPlayerEngaged__Fv(void);

void Level06UberDoorUnlockLogic_Update__FP4Mobyf(Moby *self, float dt)
{
    UberDoorUnlockLogicParams *params = self->params;

    if (Alert_IsPlayerEngaged__Fv()
        || (params->blocker != 0 && (params->blocker->flags & 1))
        || (params->lock != 0 && params->lock->mode != 2)
        || (params->target != 0 && !params->targetMustBeGone && (params->target->flags & 1)
            && params->target->mode != params->targetMode)
        || (params->target != 0 && params->targetMustBeGone && (params->target->flags & 1))
        || params->alwaysLocked) {
        self->mode = 1;
        params->lights[0]->color = 0xFF2020FF;
        params->lights[1]->color = 0xFF2020FF;
    } else {
        self->mode = 0;
        params->lights[0]->color = 0xFF00FF00;
        params->lights[1]->color = 0xFF00FF00;
    }
}
