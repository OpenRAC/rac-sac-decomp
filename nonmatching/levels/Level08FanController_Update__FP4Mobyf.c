/* Level08FanController_Update__FP4Mobyf -- 392 bytes. LEVEL22.REL 0x0F0BB0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x5C; 7 of 98 words differ.
 * Branch structure and all calls match. In the setup block for state 1,
 * retail materialises the 0.3 constant and the player pointer high half
 * before the state-byte store and then stores the timer; the compiled code
 * stores the state byte first and delays the constant, so those stores and
 * loads are reordered. The relocation records at the player-global loads
 * also differ in form: the compiled object carries named high and low
 * relocations there, while retail's records at those points are packed or
 * local. Mismatch class is scheduling, plus relocation form.
 *
 * Fan-controller state machine: in the idle state it waits for the control
 * block's first moby to reach a state, then starts a 0.3-second timer and
 * takes control from the player; in the running state it starts fans one at
 * a time on the timer, and afterwards it hands control back once the enemy
 * is clear.
 *
 * Reopen by changing where the 0.3 constant lives, for example one shared
 * constant used by both the assignment and the comparison, or by swapping
 * the order of the timer and state assignments.
 */
typedef struct Moby Moby;

typedef struct Level08Ctl {
    Moby *first;                /* 0x00 */
    Moby *fan[5];               /* 0x04 */
    Moby *enemy;                /* 0x18 */
} Level08Ctl;

typedef struct Level08Ext {
    unsigned int index;         /* 0x00 */
    unsigned char active;       /* 0x04 */
} Level08Ext;

struct Moby {
    unsigned char pad_00[0x45];
    unsigned char state45;      /* 0x45 */
    unsigned char state46;      /* 0x46 */
    unsigned char pad_47[0x0D];
    Level08Ctl *ctl;            /* 0x54 */
    Level08Ext *ext;            /* 0x58 */
    unsigned char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    unsigned char pad_68[8];
    float timer;                /* 0x70 */
};

typedef struct Player Player;

extern Player *g_pActivePlayer;

extern int FIRSTPERSON_IsActive__FP6PLAYER(Player *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(Player *player, unsigned char flag);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CutCam2_Activate__FP4Moby(Moby *moby);
extern void MOBY_SetEnemyCanUpdate__Fb(unsigned char enable);
extern unsigned char MOBY_GetEnemyCanUpdate__Fv(void);
extern void Level08Fan_Start__FP4Moby(Moby *moby);

void Level08FanController_Update__FP4Mobyf(Moby *self, float dt)
{
    Level08Ctl *ctl;
    Level08Ext *ext;
    float timer;
    int state;

    ctl = self->ctl;
    ext = self->ext;

    state = self->state46;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                if (ctl->first->state45 == 2) {
                    self->timer = 0.3f;
                    self->state46 = 1;
                    if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
                        FIRSTPERSON_ExitState__FP6PLAYERb(g_pActivePlayer, 0);
                    }
                    CONTROLLER_SetActiveContext__FUi(0x200);
                    ext->active = 1;
                    CutCam2_Activate__FP4Moby(ctl->enemy);
                    MOBY_SetEnemyCanUpdate__Fb(0);
                }
            }
        }
    } else {
        timer = self->timer + dt;
        self->timer = timer;
        if (0.3f <= timer) {
            Level08Fan_Start__FP4Moby(ctl->fan[ext->index]);
            self->timer = 0.0f;
            ext->index = ext->index + 1;
            if (ext->index >= 5) {
                self->state46 = 2;
            }
        }
    }

    if (ext->active == 0) {
        return;
    }
    if (MOBY_GetEnemyCanUpdate__Fv() == 0) {
        if (ctl->enemy->state45 == 3) {
            MOBY_SetEnemyCanUpdate__Fb(1);
            self->state45 = 2;
        }
    }
    if (ctl->enemy->flags & 6) {
        CONTROLLER_SetActiveContext__FUi(2);
        ext->active = 0;
    }
}
