/* DestroyMoby__17Lvl01TankTakeDown -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the take-down for the skill point when its condition holds, plays the
 * tank's destruction sound and ends the enemy take-down.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct SkillPointTempData {
    char pad_00[0x9];
    unsigned char tankTakeDowns;    /* 0x09 */
    char pad_0A[0x3];
    unsigned char unk_0D;           /* 0x0D */
} SkillPointTempData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
} State;

extern SkillPointTempData g_skillPointTempData;
extern const SOUND_ASSET_HANDLE D_L01_003B07C0;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int a, float b,
    float c, float d);
extern void DestroyMoby__13EnemyTakeDown(State *self);

void DestroyMoby__17Lvl01TankTakeDown(State *self)
{
    if (g_skillPointTempData.unk_0D > 0 && g_skillPointTempData.unk_0D < 0x40) {
        g_skillPointTempData.tankTakeDowns++;
    }
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003B07C0,
        &self->machine->moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    DestroyMoby__13EnemyTakeDown(self);
}
