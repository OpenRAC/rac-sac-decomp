/* End__15GadgetBotFollow -- 48 bytes. LEVEL4.REL 0x0E9D28 (4 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 4 of 12 words differ.
 * Retail reads the field at 0x54 of the mid record before the one at 0x58,
 * while the compiled code reads 0x58 first, so the loads are reordered and
 * the following register assignments differ. Mismatch class: load ordering
 * / instruction scheduling, with a knock-on register allocation change.
 *
 * Stops the chase of an enemy controller attached to a follow state, by
 * walking owner to mid record and passing the controller's moby and its
 * chase state to the stop routine.
 *
 * Reopen with the field reads written so the moby field is consumed first
 * (for instance dereferencing the moby in the call argument expression and
 * the controller state afterwards without named locals), or look at a
 * sibling follow-state End function whose source is known to see which
 * order its reads take.
 */
typedef struct FollowMoby {
    char pad_00[0x34];
    unsigned char *ctrlMoby;    /* 0x34 */
} FollowMoby;

typedef struct FollowCtrl {
    char pad_00[0x208];
    unsigned int chaseState;    /* 0x208 */
} FollowCtrl;

typedef struct FollowMid {
    char pad_00[0x54];
    FollowMoby *moby;           /* 0x54 */
    FollowCtrl *ctrl;           /* 0x58 */
} FollowMid;

typedef struct FollowOwner {
    char pad_00[0x10];
    FollowMid *mid;             /* 0x10 */
} FollowOwner;

typedef struct FollowState {
    char pad_00[0x4];
    FollowOwner *owner;         /* 0x4 */
} FollowState;

extern void EnemyController_StopChase__FP4MobyUi(void *moby, unsigned int state);

void End__15GadgetBotFollow(FollowState *self)
{
    FollowMid *mid = self->owner->mid;
    FollowMoby *moby = mid->moby;
    unsigned int state = mid->ctrl->chaseState;

    EnemyController_StopChase__FP4MobyUi(moby->ctrlMoby, state);
}
