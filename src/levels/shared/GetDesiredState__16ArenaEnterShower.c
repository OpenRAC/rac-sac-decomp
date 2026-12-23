/* GetDesiredState__16ArenaEnterShower -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the entrance until it is finished, then marks the enemy as arrived
 * and gives the state that follows, or the default one.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct EnterData {
    unsigned char step;         /* 0x00 */
    unsigned char done;         /* 0x01 */
    float timer;                /* 0x04 */
    float fallSpeed;            /* 0x08 */
} EnterData;

typedef struct ArenaBehavior {
    char pad_00[0xC];
    EnterData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} ArenaBehavior;

typedef struct ArenaEnter {
    int unk_00;
    ArenaBehavior *behavior;    /* 0x04 */
    char pad_08[0x20];
    struct ArenaEnter *next;    /* 0x28 */
} ArenaEnter;

extern ArenaEnter *GetDesiredStateDefault__12StateMachine(ArenaBehavior *behavior);

ArenaEnter *GetDesiredState__16ArenaEnterShower(ArenaEnter *self)
{
    if (self->behavior->data->done) {
        self->behavior->moby->flags |= 0x10;
        if (self->next != 0)
            return self->next;
        return GetDesiredStateDefault__12StateMachine(self->behavior);
    }
    return self;
}
