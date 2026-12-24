/* Update__14Lvl01TankMeleef -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the tank's detection and its melee attack, then turns it towards its
 * navigation target.
 */

typedef struct AlertInfo {
    void *data;             /* 0x00 */
    const void *config;     /* 0x04 */
    struct Moby *observer;  /* 0x08 */
} AlertInfo;

typedef struct Moby {
    float matrix[4][4];     /* 0x00 */
    char pad_40[0x14];
    void *params;           /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct TankMelee {
    char pad_00[0x4];
    StateMachine *machine;  /* 0x04 */
    char pad_08[0x10];
    AlertInfo *alert;       /* 0x18 */
} TankMelee;

extern const char D_L01_002AC9F0[];
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *observer, Moby *moby, const void *config, void *data, const void *matrix, unsigned int level);
extern void Update__16ConditionalMeleef(TankMelee *self, float dt);
extern void Navigate_TurnTowards__FP8NavigateP4MobyUiPC14NavigateParams(void *nav, Moby *moby, unsigned int flags, const void *params);

void Update__14Lvl01TankMeleef(TankMelee *self, float dt)
{
    Moby *moby = self->machine->moby;
    void *nav = moby->params;
    AlertInfo *alert = self->alert;

    Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(
        alert->observer, moby, alert->config, alert->data, moby, 2);
    Update__16ConditionalMeleef(self, dt);
    Navigate_TurnTowards__FP8NavigateP4MobyUiPC14NavigateParams(nav, moby, 0, D_L01_002AC9F0);
}
