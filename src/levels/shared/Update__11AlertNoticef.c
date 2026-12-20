/* Update__11AlertNoticef -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Alerts the moby held by this notice toward the default target position.
 */

struct Moby;

typedef struct AlertNoticeTarget {
    char pad_0[0x8];
    struct Moby *moby;      /* 0x08 */
} AlertNoticeTarget;

typedef struct AlertNotice {
    char pad_0[0xC];
    AlertNoticeTarget *target;  /* 0x0C */
} AlertNotice;

extern void *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(struct Moby *moby, void *pos);

void Update__11AlertNoticef(AlertNotice *self, float dt)
{
    AlertNoticeTarget *target = self->target;

    Alert_SetAlerted__FP4MobyPC4VEC3(target->moby, ENEMYTARGET_GetTargetPos__FUi(0));
}
