/* Begin__16ArenaEnterShower -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the entrance data and gives the enemy its suds and towel before the
 * common entrance setup.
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

extern void Arena4_EnemyAddSudz__FP4Moby(Moby *moby);
extern void Arena4_EnemyAddTowel__FP4Moby(Moby *moby);
extern void Begin__10ArenaEnter(ArenaEnter *self);

void Begin__16ArenaEnterShower(ArenaEnter *self)
{
    Moby *moby = self->behavior->moby;
    EnterData *data = self->behavior->data;

    data->done = 0;
    data->step = 0;
    data->timer = 0.0f;
    data->fallSpeed = 0.0f;
    Arena4_EnemyAddSudz__FP4Moby(moby);
    Arena4_EnemyAddTowel__FP4Moby(moby);
    Begin__10ArenaEnter(self);
}
