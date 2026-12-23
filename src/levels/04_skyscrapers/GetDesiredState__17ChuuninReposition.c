/* GetDesiredState__17ChuuninReposition -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows the usual way to a point, but when that would lead back to the attack
 * while the chuunin is still in mode 4 it starts this state over.
 */

typedef struct State {
    int unk_00;
    struct StateMachine *machine;     /* +0x04 */
    const struct StateVtable *vtbl;   /* +0x08 */
} State;

typedef struct StateVtable {
    char pad_00[0x20];
    short beginDelta;                 /* +0x20 */
    short beginIndex;
    void (*begin)(void *self);        /* +0x24 */
} StateVtable;

typedef struct ChuuninContent {
    char pad_00[0x90];
    State unk_90;                     /* +0x90 */
} ChuuninContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;               /* +0x45 */
    char pad_46[0x12];
    ChuuninContent *content;          /* +0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

extern State *GetDesiredState__20BasicNavigateToPoint(State *self);

State *GetDesiredState__17ChuuninReposition(State *self)
{
    Moby *moby = self->machine->moby;
    ChuuninContent *content = moby->content;
    State *next = GetDesiredState__20BasicNavigateToPoint(self);

    if (next == &content->unk_90 && moby->mode == 4) {
        self->vtbl->begin((char *)self + self->vtbl->beginDelta);
        next = self;
    }
    return next;
}
