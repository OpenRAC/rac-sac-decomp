/* CanActivate__17ExpatGondola_Fire -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the expat fire when its attack delay is over, the target is at least three units
 * away, and the player is on the same gondola or the expat is on the screen.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct ExpatData {
    char pad_00[0x20];
    struct Moby *controller;        /* 0x20 */
    char pad_24[0x70];
    float attackDelay;              /* 0x94 */
    char pad_98[0x58];
    struct Moby *gondola;           /* 0xF0 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_Fire {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_Fire;

extern float ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);
extern Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(Moby *moby);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);

int CanActivate__17ExpatGondola_Fire(ExpatGondola_Fire *self)
{
    Moby *moby = self->machine->moby;
    ExpatData *data = moby->data;

    if (data->attackDelay != 0.0f || ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(0, &moby->pos) < 9.0f)
        return 0;
    return Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(data->controller) == data->gondola
        || GU_IsOnScreen__FPC4VEC3(&moby->pos);
}
