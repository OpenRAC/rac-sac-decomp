/* End__11CPKnockback -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the navigation of the pirate where the knockback has left it.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Navigate;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    struct Navigate *params;        /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(struct Navigate *navigate, VEC4 *position);

void End__11CPKnockback(State *self)
{
    Moby *moby = self->machine->owner;

    Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(moby->params, &moby->pos);
}
