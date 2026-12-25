/* Kingpin_Update__FP4Mobyf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the state machine of the kingpin and, unless he has caught Clank or a first
 * person view is in the way, queues the drawing of the distance meter.
 * The result of the queue registration is dropped.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct KingpinVars {
    char pad_00[0x9C];
    unsigned char field_9C;         /* 0x9C */
    char pad_9D[0x4B];
    StateMachine machine;           /* 0xE8 */
    char pad_F0[0x50];
    State capturedClank;            /* 0x140 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x58];
    KingpinVars *vars;              /* 0x58 */
} Moby;

typedef struct PLAYER PLAYER;
typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;

extern PLAYER *g_pActivePlayer;
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender[];

extern void Update__12StateMachinef(StateMachine *self, float dt);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int WEAPON_PlayerHasFirstPersonHUD__FP6PLAYER(PLAYER *player);
extern void Kingpin_DrawDistanceMeter__FPv(void *arg);
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(tCALLBACKQUEUE_DATA *queue,
                                                                   void (*fn)(void *), void *arg);

void Kingpin_Update__FP4Mobyf(Moby *self, float dt)
{
    KingpinVars *vars = self->vars;
    StateMachine *machine = &vars->machine;
    PLAYER *player;

    vars->field_9C = 0;
    Update__12StateMachinef(machine, dt);
    player = g_pActivePlayer;
    if (machine->current != &vars->capturedClank) {
        if (!FIRSTPERSON_IsActive__FP6PLAYER(player) || !WEAPON_PlayerHasFirstPersonHUD__FP6PLAYER(player))
            CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(
                HUD_CallbackQuePostRender, Kingpin_DrawDistanceMeter__FPv, self);
    }
}
