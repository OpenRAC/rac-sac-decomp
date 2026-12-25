/* Begin__14ClankSuperKick -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the super kick as a punch, restarts the animation translator of the player
 * and spawns the streak that follows the kick.
 */

typedef struct Moby Moby;
typedef struct FistStreakConfig FistStreakConfig;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

typedef struct PLAYER {
    char pad_0000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_0264[0xEF0];
    AnimTranslator translator;      /* 0x1154 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern const FistStreakConfig D_L01_002AB4D8;

extern void Begin__5Punch(State *self);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void FistStreak_Spawn__FP4MobyPC16FistStreakConfig(Moby *moby, const FistStreakConfig *config);

void Begin__14ClankSuperKick(State *self)
{
    PLAYER *player = self->machine->player;

    Begin__5Punch(self);
    AnimTranslator_Start__FP14AnimTranslatorb(&player->translator, 1);
    FistStreak_Spawn__FP4MobyPC16FistStreakConfig(self->machine->player->moby, &D_L01_002AB4D8);
}
