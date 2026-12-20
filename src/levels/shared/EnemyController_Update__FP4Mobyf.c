/* EnemyController_Update__FP4Mobyf -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the enemy controller: when the controller's trigger
 * volume holds the target, destroys the controller's spawned mobys; then
 * updates the controller state and its enemies and runs the collision passes
 * for this frame.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    void *first;                /* 0x00 */
    char pad04[0x1C];
} Slot;

typedef struct {
    Slot slots[12];             /* 0x000 */
    char pad180[0x18C - 0x180];
    unsigned int target;        /* 0x18C */
    int cnt190;                 /* 0x190 */
    unsigned char b194;         /* 0x194 */
    unsigned char b195;         /* 0x195 */
} Ctrl;

typedef struct {
    char pad00[0xC];
    void *trig;                 /* 0x0C */
    char pad10[0x24 - 0x10];
    unsigned char b24;          /* 0x24 */
    char pad25[0x28 - 0x25];
    unsigned char b28;          /* 0x28 */
} CtrlOwner;

typedef struct Moby Moby;

struct Moby {
    char pad00[0x45];
    unsigned char state;        /* 0x45 */
    char pad46[0x54 - 0x46];
    CtrlOwner *owner;           /* 0x54 */
    Ctrl *ctrl;                 /* 0x58 */
};

extern int D_L01_0026B700;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int id, Vec4 *out);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(void *trig, Vec4 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *m, int a, int b, int c);
extern void EnemyController_UpdateState__FP4Moby(Moby *m);
extern void EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvars(Ctrl *c, CtrlOwner *o);
extern void EnemyController_ChooseRangedAttackers__FP22EnemyControllerContentP20EnemyControllerPvars(Ctrl *c, CtrlOwner *o);
extern unsigned int EnemyController_UpdateEnemies__FP22EnemyControllerContentP21EnemyCtrlr_UpdateDatafPUc(Ctrl *c, char *upd, float dt, unsigned char *flag);
extern void EnemyController_EnemyCollision__FP21EnemyCtrlr_UpdateDataUi(char *upd, unsigned int n);
extern void EnemyController_EnvCollision__FP21EnemyCtrlr_UpdateDataUiPUcUc(char *upd, unsigned int n, unsigned char *env, unsigned char flag);
extern void EnemyController_TangleVineCollision__FP21EnemyCtrlr_UpdateDataUi(char *upd, unsigned int n);
extern void EnemyController_PlayerCollision__FP21EnemyCtrlr_UpdateDataUi(char *upd, unsigned int n);

void EnemyController_Update__FP4Mobyf(Moby *self, float dt)
{
    Vec4 pos;
    char upd[0x180];
    unsigned char flag;
    Ctrl *ctrl;
    CtrlOwner *owner;
    unsigned int n;
    unsigned int i;

    owner = self->owner;
    ctrl = self->ctrl;
    if (owner->trig != 0) {
        ENEMYTARGET_GetTargetPos__FUiP4VEC3(ctrl->target, &pos);
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(owner->trig, &pos) != 0) {
            for (i = 0; i < 12; i++) {
                if (ctrl->slots[i].first != 0) {
                    MOBY_DestroyMoby__FP4MobybN21(ctrl->slots[i].first, 0, 1, 1);
                }
            }
            if (owner->b28 != 0) {
                MOBY_DestroyMoby__FP4MobybN21(self, 0, 1, 1);
                return;
            }
        }
    }
    EnemyController_UpdateState__FP4Moby(self);
    if (self->state == 2) {
        return;
    }
    flag = 0;
    if (ctrl->b194 != 0) {
        EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvars(ctrl, owner);
    }
    if (ctrl->b195 != 0) {
        EnemyController_ChooseRangedAttackers__FP22EnemyControllerContentP20EnemyControllerPvars(ctrl, owner);
    }
    n = EnemyController_UpdateEnemies__FP22EnemyControllerContentP21EnemyCtrlr_UpdateDatafPUc(ctrl, upd, dt, &flag);
    ctrl->cnt190 = ctrl->cnt190 + 1;
    if (n != 0) {
        EnemyController_EnemyCollision__FP21EnemyCtrlr_UpdateDataUi(upd, n);
        if (owner->b24 != 0) {
            EnemyController_EnvCollision__FP21EnemyCtrlr_UpdateDataUiPUcUc(upd, n, (unsigned char *)ctrl + 0x196, flag);
        }
        if (D_L01_0026B700 != 0) {
            EnemyController_TangleVineCollision__FP21EnemyCtrlr_UpdateDataUi(upd, n);
        }
        EnemyController_PlayerCollision__FP21EnemyCtrlr_UpdateDataUi(upd, n);
    }
}
