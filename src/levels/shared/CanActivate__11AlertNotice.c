/* CanActivate__11AlertNotice -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The notice state can start when it was requested, and start again only after
 * its animation has ended.
 */

typedef struct Moby Moby;

struct AlertNotice;

typedef struct StateMachine {
    int field_00;
    struct AlertNotice *current;    /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct AlertNotice {
    int field_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[0xC];
    int request;                    /* 0x14 */
} AlertNotice;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

unsigned char CanActivate__11AlertNotice(AlertNotice *self)
{
    if (self->machine->current != self) {
        return self->request == 1;
    }
    return MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1) ^ 1;
}
