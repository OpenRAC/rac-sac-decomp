/* Lvl01ButtonHandlerStatueOn_Update__FP4Mobyf -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits until both buttons are gone, then turns the statue arm on, shows it for a second
 * and plays the cut camera before giving control back to the player.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;                             /* 0x3C */
    void *type;                             /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct StatueOnParams {
    Moby *arm;                              /* 0x00 */
    Moby *button1;                          /* 0x04 */
    Moby *button2;                          /* 0x08 */
    Moby *camera;                           /* 0x0C */
} StatueOnParams;

typedef struct MATRIX4 MATRIX4;
typedef MATRIX4 *(*CameraUpdateCallback)(float *, float *, int, void *);

typedef struct PLAYER PLAYER;
typedef struct ActivePlayer { PLAYER *player; } ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void Lvl01StatueArm_TurnOn__FP4Mobyb(Moby *moby, int immediate);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *, float *, int id, void *arg);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdateCallback callback, void *arg);
extern void CAMERA_PopSystemUpdate__F14CameraSystemID(int id);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void CutCamera_Activate__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Lvl01ButtonHandlerStatueOn_Update__FP4Mobyf(Moby *self, float dt)
{
    StatueOnParams *params = self->params;

    switch (self->mode) {
    case 0:
        if (!(params->button1->flags & 1) && !(params->button2->flags & 1)) {
            if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer.player)) {
                FIRSTPERSON_ExitState__FP6PLAYERb(g_pActivePlayer.player, 0);
            }
            CONTROLLER_SetActiveContext__FUi(0x200);
            Lvl01StatueArm_TurnOn__FP4Mobyb(params->arm, 1);
            self->mode = 1;
        }
        break;
    case 1:
        CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
        self->timer = 0.0f;
        self->mode = 2;
        MOBY_SetEnemyCanUpdate__Fb(0);
        break;
    case 2:
        self->timer += dt;
        if (self->timer > 1.0f) {
            CAMERA_PopSystemUpdate__F14CameraSystemID(0);
            CutCamera_Activate__FP4Moby(params->camera);
            self->mode = 3;
        }
        break;
    case 3:
        if (params->camera->flags & 6) {
            CONTROLLER_SetActiveContext__FUi(2);
            MOBY_SetEnemyCanUpdate__Fb(1);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
