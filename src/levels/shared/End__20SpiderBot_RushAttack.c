/* End__20SpiderBot_RushAttack -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the rush attack: picks the accuracy modifier of the bot, which stays on
 * only when its arena data is in mode 3.
 */

struct Moby;

typedef struct ArenaInfo {
    char pad_00[0x24];
    unsigned char mode;             /* 0x24 */
} ArenaInfo;

typedef struct StateMachine {
    char pad_00[0xC];
    ArenaInfo *info;                /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct SpiderBot_RushAttack {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} SpiderBot_RushAttack;

extern void ArenaSpiderBot_ModAccuracy__FP4MobyUib(struct Moby *moby, unsigned int modifier, int enable);

void End__20SpiderBot_RushAttack(SpiderBot_RushAttack *self)
{
    StateMachine *machine = self->machine;
    struct Moby *moby = machine->moby;

    if (machine->info->mode == 3) {
        ArenaSpiderBot_ModAccuracy__FP4MobyUib(moby, 2, 1);
    } else {
        ArenaSpiderBot_ModAccuracy__FP4MobyUib(moby, 2, 0);
    }
}
