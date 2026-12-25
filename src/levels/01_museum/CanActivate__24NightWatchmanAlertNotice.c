/* CanActivate__24NightWatchmanAlertNotice -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the alert notice may run: while a flag of the watchman's
 * parameters is clear the common rule holds; otherwise a running notice waits for
 * its animation to end, and a new one needs a status of zero and a nonzero alert
 * level.
 */

typedef struct WatchmanParams {
    char pad_00[0x44];
    unsigned char field_44;                 /* 0x44 */
} WatchmanParams;

typedef struct Moby {
    char pad_00[0x54];
    WatchmanParams *params;                 /* 0x54 */
} Moby;

struct NightWatchmanAlertNotice;

typedef struct StateMachine {
    char pad_00[4];
    struct NightWatchmanAlertNotice *current;   /* 0x04 */
    char pad_08[8];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct AlertData {
    char pad_00[0x10];
    int level;                              /* 0x10 */
} AlertData;

typedef struct AlertNoticeTarget {
    AlertData *data;                        /* 0x00 */
} AlertNoticeTarget;

typedef struct NightWatchmanAlertNotice {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    AlertNoticeTarget *target;              /* 0x0C */
    char pad_10[4];
    int status;                             /* 0x14 */
} NightWatchmanAlertNotice;

extern unsigned char CanActivate__11AlertNotice(NightWatchmanAlertNotice *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

static __inline__ unsigned char IsReady(const NightWatchmanAlertNotice *self)
{
    if (self->status)
        return 0;
    return self->target->data->level != 0;
}

unsigned char CanActivate__24NightWatchmanAlertNotice(NightWatchmanAlertNotice *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;

    if (moby->params->field_44 == 0)
        return CanActivate__11AlertNotice(self);
    if (machine->current == self)
        return MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) ^ 1;
    return IsReady(self);
}
