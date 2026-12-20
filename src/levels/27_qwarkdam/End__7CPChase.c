/* End__7CPChase -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the chase of the enemy controller attached to this chase state.
 */

typedef struct ChaseMoby {
    char pad_00[0x34];
    unsigned char *ctrlMoby;    /* 0x34 */
} ChaseMoby;

typedef struct ChaseCtrl {
    char pad_00[0x10C];
    unsigned int chaseState;    /* 0x10C */
} ChaseCtrl;

typedef struct ChaseMid {
    char pad_00[0x54];
    ChaseMoby *moby;            /* 0x54 */
    ChaseCtrl *ctrl;            /* 0x58 */
} ChaseMid;

typedef struct ChaseOwner {
    char pad_00[0x10];
    ChaseMid *mid;              /* 0x10 */
} ChaseOwner;

typedef struct ChaseState {
    char pad_00[0x4];
    ChaseOwner *owner;          /* 0x4 */
} ChaseState;

extern void EnemyController_StopChase__FP4MobyUi(void *moby, unsigned int state);

void End__7CPChase(ChaseState *self)
{
    ChaseMid *mid = self->owner->mid;

    EnemyController_StopChase__FP4MobyUi(mid->moby->ctrlMoby, mid->ctrl->chaseState);
}
