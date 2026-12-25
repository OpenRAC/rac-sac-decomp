/* CanActivate__24ExpatGondola_GondolaJump -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the expat jump when it stands on a gondola other than the player's.
 */

struct Moby;

typedef struct ExpatData {
    char pad_00[0x20];
    struct Moby *controller;        /* 0x20 */
    char pad_24[0xCC];
    struct Moby *gondola;           /* 0xF0 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_GondolaJump {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_GondolaJump;

extern Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(Moby *moby);

int CanActivate__24ExpatGondola_GondolaJump(ExpatGondola_GondolaJump *self)
{
    ExpatData *data = self->machine->moby->data;

    if (data->gondola == 0)
        return 0;
    return Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(data->controller) != data->gondola;
}
