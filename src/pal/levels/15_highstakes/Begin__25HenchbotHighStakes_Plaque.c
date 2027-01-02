/* Begin__25HenchbotHighStakes_Plaque -- 124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts following the path to the plaque and stores a random number from
 * 75 to 100 in the henchbot.
 */

typedef struct Moby {
    char pad_00[0x70];
    float field_70;                 /* 0x70 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern int rand(void);
extern void Begin__18HenchbotFollowPath(State *self);

static __inline__ float RandomAbove(float range, float min)
{
    return (float)rand() * (1.0f / 2147483648.0f) * range + min;
}

void Begin__25HenchbotHighStakes_Plaque(State *self)
{
    Moby *moby;

    Begin__18HenchbotFollowPath(self);
    moby = self->machine->moby;
    moby->field_70 = RandomAbove(25.0f, 75.0f);
}
