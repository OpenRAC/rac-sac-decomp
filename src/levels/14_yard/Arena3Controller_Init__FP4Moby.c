/* Arena3Controller_Init__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the controller of the prison yard arena: its timers, the level and
 * movies that follow, and the skill point flags of the fight.
 */

typedef struct Arena3ControllerState {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    float field_08;                         /* 0x08 */
    int field_0C;                           /* 0x0C */
} Arena3ControllerState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    Arena3ControllerState *state;           /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern unsigned char g_skillPointTempData[];
extern void CHEAT_FakeDeactivateWeaponSwitching__Fv(void);
extern void Arena_Init__FP4Moby(Moby *self);
extern void Arena_SetLevelToLoad__FUi(unsigned int level);
extern void Arena_SetEnterMovie__FUi(unsigned int movie);
extern void Arena_SetExitMovie__FUi(unsigned int movie);
extern int Arena_IsSpecialTreehouseInit__Fv(void);

int Arena3Controller_Init__FP4Moby(Moby *self)
{
    Arena3ControllerState *state = self->state;

    state->field_08 = 0.1f;
    state->field_00 = 0;
    state->field_04 = 0;
    state->field_0C = 0;
    CHEAT_FakeDeactivateWeaponSwitching__Fv();
    Arena_Init__FP4Moby(self);
    Arena_SetLevelToLoad__FUi(15);
    Arena_SetEnterMovie__FUi(15);
    Arena_SetExitMovie__FUi(2);
    if (!g_moby_firstInit && !Arena_IsSpecialTreehouseInit__Fv()) {
        self->mode = 1;
    }
    g_skillPointTempData[13] = 0;
    g_skillPointTempData[12] = 0;
    return 1;
}
