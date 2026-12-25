/* Begin__24ExpatGondola_GondolaJump -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the jump to the other gondola: picks the kind of jump by whether the player is
 * on the expat's own gondola, and marks the expat as jumping.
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
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct JumpData {
    char pad_00[0x14];
    int unk_14;
    unsigned char toPlayer;         /* 0x18 */
} JumpData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_GondolaJump {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    struct ExpatGondola_GondolaJump *next; /* 0x0C */
} ExpatGondola_GondolaJump;

extern Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(Moby *moby);
extern void StartJump__24ExpatGondola_GondolaJump15GondolaJumpTypebN22(ExpatGondola_GondolaJump *self, int type,
                                                                      int a, int b, int c);

void Begin__24ExpatGondola_GondolaJump(ExpatGondola_GondolaJump *self)
{
    Moby *moby = self->machine->moby;
    JumpData *jump = self->machine->data;
    ExpatData *data = moby->data;

    if (data->gondola == Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(data->controller)) {
        StartJump__24ExpatGondola_GondolaJump15GondolaJumpTypebN22(self, 2, 1, 1, 0);
        jump->toPlayer = 0;
    } else {
        StartJump__24ExpatGondola_GondolaJump15GondolaJumpTypebN22(self, 1, 1, 1, 0);
        jump->toPlayer = 1;
    }
    self->next = self;
    jump->unk_14 = 0;
    moby->flags |= 0x1000000;
}
