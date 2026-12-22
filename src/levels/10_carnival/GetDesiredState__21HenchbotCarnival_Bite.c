/* GetDesiredState__21HenchbotCarnival_Bite -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the henchbot which state it wants, remembers the answer, then picks the next
 * state like any melee attack.
 */

typedef struct Moby Moby;

typedef struct EnemyBrain {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} EnemyBrain;

typedef struct HenchbotBite {
    char pad_00[0x4];
    EnemyBrain *brain;              /* 0x04 */
    char pad_08[0x8];
    int henchbotState;              /* 0x10 */
} HenchbotBite;

extern int HenchbotCarnival_GetDesiredState__FP4Moby(Moby *moby);
extern int GetDesiredState__10BasicMelee(HenchbotBite *self);

int GetDesiredState__21HenchbotCarnival_Bite(HenchbotBite *self)
{
    self->henchbotState = HenchbotCarnival_GetDesiredState__FP4Moby(self->brain->moby);
    return GetDesiredState__10BasicMelee(self);
}
