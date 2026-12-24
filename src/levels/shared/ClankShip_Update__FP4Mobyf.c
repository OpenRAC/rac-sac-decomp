/* ClankShip_Update__FP4Mobyf -- 1404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the arrival of Clank's ship: it flies in along a path with the player
 * on board, lands, hands the camera back, takes off again and leaves along a
 * second path, after which the ship is destroyed.
 * Phase 0 tests the camera's flag twice, before and after clearing the motion;
 * the retail code reads and tests it both times.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 left, up, at, pos; } MATRIX4;

struct Curve;
struct State;
struct StateMachine;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[6];
    unsigned char phase;    /* 0x46 */
    char pad_47[0xD];
    void *params;           /* 0x54 */
    void *vars;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;     /* 0x64 */
    char pad_68[4];
    unsigned int color;     /* 0x6C */
    float timer;            /* 0x70 */
} Moby;

typedef struct ShipParams {
    Moby *camera;           /* 0x00 */
    struct Curve *arrival;  /* 0x04 */
    struct Curve *departure; /* 0x08 */
} ShipParams;

typedef struct ShipVars {
    VEC3 field_00;          /* 0x00 */
    int pad_0C;
    VEC3 pos;               /* 0x10 */
    int pad_1C;
    unsigned char field_20; /* 0x20 */
    unsigned char field_21; /* 0x21 */
} ShipVars;

typedef struct PLAYER {
    MATRIX4 matrix;         /* 0x000 */
    char pad_40[0x220];
    Moby *moby;             /* 0x260 */
    char pad_264[0x850];
    char machine[0x204];    /* 0xAB4 */
    char cutsceneState[0x49C]; /* 0xCB8 */
    char translator[4];     /* 0x1154 */
} PLAYER;

typedef struct SoundHandle { int data[2]; } SoundHandle;

extern struct ActivePlayer { PLAYER *player; } g_pActivePlayer;
extern VEC3 g_zeroVec3;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern SoundHandle D_L04_003CD560;
extern SoundHandle D_L04_003CD568;

extern void CutCamera_Activate__FP4Moby(Moby *camera);
extern int ClankShip_UpdatePathFollow__FP4MobyP5Curve(Moby *self, struct Curve *path);
extern int ClankShip_UpdateFindGround__FP4Moby(Moby *self);
extern int ClankShip_UpdateCamFollow__FP4MobyT0(Moby *self, Moby *camera);
extern int ClankShip_UpdateLeaveGround__FP4Moby(Moby *self);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void AnimTranslator_Start__FP14AnimTranslatorb(void *translator, int restart);
extern void AnimTranslator_Stop__FP14AnimTranslator(void *translator);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* Sounds are heard from the given place instead of the player's camera. */
static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

/* The player rides on the ship. */
static __inline__ void AttachPlayer(PLAYER *player, const Moby *ship)
{
    player->matrix.at.x = ship->matrix.at.x;
    player->matrix.at.y = ship->matrix.at.y;
    player->matrix.at.z = ship->matrix.at.z;
    player->matrix.at.w = ship->matrix.at.w;
    player->matrix.left.x = ship->matrix.left.x;
    player->matrix.left.y = ship->matrix.left.y;
    player->matrix.left.z = ship->matrix.left.z;
    player->matrix.left.w = ship->matrix.left.w;
    player->matrix.up.x = ship->matrix.up.x;
    player->matrix.up.y = ship->matrix.up.y;
    player->matrix.up.z = ship->matrix.up.z;
    player->matrix.up.w = ship->matrix.up.w;
    player->matrix.pos.x = ship->matrix.pos.x;
    player->matrix.pos.y = ship->matrix.pos.y;
    player->matrix.pos.z = ship->matrix.pos.z;
    player->matrix.pos.w = ship->matrix.pos.w;
}

void ClankShip_Update__FP4Mobyf(Moby *self, float dt)
{
    ShipParams *params = (ShipParams *)self->params;
    ShipVars *v = (ShipVars *)self->vars;
    PLAYER *player = g_pActivePlayer.player;

    self->timer += dt;
    switch (self->phase) {
    case 0:
        if (!(params->camera->flags & 1)) {
            self->phase = 4;
            break;
        }
        CopyVec3(&v->field_00, &g_zeroVec3);
        CopyVec3(&v->pos, &g_zeroVec3);
        v->field_20 = 0;
        v->field_21 = 0;
        if (params->camera->flags & 1) {
            CutCamera_Activate__FP4Moby(params->camera);
            OverrideListener(&params->camera->matrix);
            self->phase = 1;
        } else {
            self->phase = 4;
        }
        ClankShip_UpdatePathFollow__FP4MobyP5Curve(self, params->arrival);
        CopyVec3((VEC3 *)&self->matrix.pos, &v->pos);
        CONTROLLER_SetActiveContext__FUi(0x1000);
        SetActiveState__12StateMachineP5State((struct StateMachine *)player->machine, (struct State *)player->cutsceneState);
        self->color = 0xFFFFFFFF;
        break;
    case 1:
        AttachPlayer(g_pActivePlayer.player, self);
        if (ClankShip_UpdatePathFollow__FP4MobyP5Curve(self, params->arrival)) {
            self->timer = 0.0f;
            self->phase = 2;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L04_003CD560, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        break;
    case 2:
        AttachPlayer(g_pActivePlayer.player, self);
        if (ClankShip_UpdateFindGround__FP4Moby(self)) {
            self->timer = 0.0f;
            self->phase = 3;
            AttachPlayer(g_pActivePlayer.player, self);
            MOBY_SnapMobyAnim__FP4MobyUif(self, 3, 0.0f);
            MOBY_SnapMobyAnim__FP4MobyUif(g_pActivePlayer.player->moby, 0x9C, 0.0f);
            self->color = 0xFF000000;
            AnimTranslator_Start__FP14AnimTranslatorb(player->translator, 1);
        }
        break;
    case 3:
        if (self->timer > MOBY_GetMobyAnimDuration__FPC4MobyUi(self, MOBY_GetMobyAnim__FPC4Moby(self)) + 0.5f) {
            if (ClankShip_UpdateCamFollow__FP4MobyT0(self, params->camera)) {
                g_update_listener_override = 0;
                self->phase = 4;
                MOBY_SnapMobyAnim__FP4MobyUif(self, 2, 1.6666666f);
                MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
                CONTROLLER_SetActiveContext__FUi(2);
                SetActiveState__12StateMachineP5State((struct StateMachine *)player->machine, 0);
                self->color = 0xFFFFFFFF;
                AnimTranslator_Stop__FP14AnimTranslator(player->translator);
            }
        }
        break;
    case 4:
        if (ClankShip_UpdateLeaveGround__FP4Moby(self)) {
            self->timer = 0.0f;
            self->phase = 5;
            v->field_21 = 0;
            v->field_20 = 0;
            CopyVec3(&v->pos, (VEC3 *)&self->matrix.pos);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L04_003CD568, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        break;
    case 5:
        if (ClankShip_UpdatePathFollow__FP4MobyP5Curve(self, params->departure))
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
}
