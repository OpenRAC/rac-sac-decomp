/* CanActivate__23ExpatGondola_ChargeShot -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The charge shot is available to an enemy allowed to use it whose attack delay
 * is over, while the player is on another gondola than its own.
 */

typedef struct Moby Moby;

typedef struct ExpatGondolaContent {
    char pad_00[0x20];
    Moby *combatController;         /* 0x20 */
    char pad_24[0x74];
    float attackDelay;              /* 0x98 */
    unsigned char canChargeShot;    /* 0x9C */
    char pad_9D[0x53];
    Moby *gondola;                  /* 0xF0 */
} ExpatGondolaContent;

struct Moby {
    char pad_00[0x58];
    ExpatGondolaContent *content;   /* 0x58 */
};

typedef struct ChargeShotData {
    unsigned char fired;            /* 0x00 */
    char pad_01[3];
    unsigned int substate;          /* 0x04 */
} ChargeShotData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeShotData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_ChargeShot {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    void *desired;                  /* 0x0C */
} ExpatGondola_ChargeShot;

extern Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(Moby *controller);

/* The one-byte result of a C++ bool function. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsPlayerOnOtherGondola(ExpatGondolaContent *content)
{
    Moby *gondola = Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(content->combatController);
    Bool other;

    other.value = gondola != 0 && content->gondola != 0 && gondola != content->gondola;
    return other;
}

int CanActivate__23ExpatGondola_ChargeShot(ExpatGondola_ChargeShot *self)
{
    ExpatGondolaContent *content = self->machine->moby->content;

    if (content->canChargeShot && content->attackDelay == 0.0f)
        return IsPlayerOnOtherGondola(content).value;
    return 0;
}
