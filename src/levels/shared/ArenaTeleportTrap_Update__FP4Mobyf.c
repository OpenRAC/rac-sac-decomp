/* ArenaTeleportTrap_Update__FP4Mobyf -- 1176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the arena trap that catches a player who falls or leaves the arena:
 * plays the death camera or the teleport effect, moves the player back and
 * takes the penalty off the player's health.
 *
 * As in the retail code, the camera matrix getter is evaluated twice, once for
 * the null test and once for the value, so its flag is tested twice.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x09];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x0E];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x224];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x10];
    float health;               /* 0x274 */
} PLAYER;

typedef struct TeleportTrapParams {
    void *catchTrigger;         /* 0x00 */
    void *safeTrigger;          /* 0x04 */
    float minHeight;            /* 0x08 */
    unsigned char teleport;     /* 0x0C */
    char pad_0D;
    unsigned char damage;       /* 0x0E */
} TeleportTrapParams;

typedef struct TeleportTrapState {
    VEC3 pos;                   /* 0x00 */
} TeleportTrapState;

typedef struct PlayerHolder {
    PLAYER *player;
} PlayerHolder;

extern PlayerHolder g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;
extern MATRIX4 D_L03_003DC818;
extern MATRIX4 D_L03_003DC7D8;
extern float D_L03_003DC858;
extern char D_L03_002D5FE8[];

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *pos, float *target, int id, void *ctx);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void PLAYER_SetUserCam__Fb(int on);
extern void PLAYER_ShowPlayerAll__Fb(int show);
extern void Teleport_Spawn__FP4MobyPC14TeleportConfig(Moby *moby, const void *config);
extern void ArenaTeleportTrap_UpdateDeathCamera__FP6PLAYER(PLAYER *player);
extern void ArenaTeleportTrap_TeleportPlayer__FP4Moby(Moby *self);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);

static __inline__ MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->m[2][0] = s->m[2][0];
    d->m[2][1] = s->m[2][1];
    d->m[2][2] = s->m[2][2];
    d->m[2][3] = s->m[2][3];
    d->m[0][0] = s->m[0][0];
    d->m[0][1] = s->m[0][1];
    d->m[0][2] = s->m[0][2];
    d->m[0][3] = s->m[0][3];
    d->m[1][0] = s->m[1][0];
    d->m[1][1] = s->m[1][1];
    d->m[1][2] = s->m[1][2];
    d->m[1][3] = s->m[1][3];
    d->m[3][0] = s->m[3][0];
    d->m[3][1] = s->m[3][1];
    d->m[3][2] = s->m[3][2];
    d->m[3][3] = s->m[3][3];
}

static __inline__ void HoldPlayer(PLAYER *player, const VEC3 *pos)
{
    CopyVec3(&player->pos, pos);
    CopyVec3(&player->moby->pos, &player->pos);
}

void ArenaTeleportTrap_Update__FP4Mobyf(Moby *self, float dt)
{
    TeleportTrapParams *params = self->params;
    TeleportTrapState *state = self->state;

    switch (self->mode) {
    case 0: {
        VEC3 *pos = &g_pActivePlayer.player->pos;

        if (params->safeTrigger != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->safeTrigger, pos)) {
            break;
        }
        if (pos->y <= params->minHeight
            || (params->catchTrigger != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->catchTrigger, pos))) {
            self->mode = 1;
            CONTROLLER_SetActiveContext__FUi(0);
        }
        break;
    }
    case 1:
        self->mode = 2;
        if (!params->teleport) {
            MATRIX4 *cam;

            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, (void *)CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L03_003DC818);
            if (CameraMatrix() != 0) {
                cam = CameraMatrix();
            } else {
                cam = &g_identityMatrix;
            }
            CopyMatrix(&D_L03_003DC818, cam);
            D_L03_003DC7D8 = D_L03_003DC818;
            D_L03_003DC858 = 0.0f;
            PLAYER_SetUserCam__Fb(1);
            self->timer = 0.4f;
        } else {
            CopyVec3(&state->pos, &g_pActivePlayer.player->pos);
            Teleport_Spawn__FP4MobyPC14TeleportConfig(g_pActivePlayer.player->moby, D_L03_002D5FE8);
            self->timer = 1.2f;
        }
        break;
    case 2: {
        PLAYER *player = g_pActivePlayer.player;

        if (!params->teleport) {
            ArenaTeleportTrap_UpdateDeathCamera__FP6PLAYER(player);
        } else {
            HoldPlayer(player, &state->pos);
            if (self->timer < 0.1f) {
                PLAYER_ShowPlayerAll__Fb(0);
            }
        }
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            if (params->teleport) {
                self->timer = 1.0f;
            } else {
                self->timer = 0.0f;
            }
            self->mode = 3;
            ArenaTeleportTrap_TeleportPlayer__FP4Moby(self);
            if (params->teleport) {
                Teleport_Spawn__FP4MobyPC14TeleportConfig(g_pActivePlayer.player->moby, D_L03_002D5FE8);
            }
        }
        break;
    }
    case 3:
        HoldPlayer(g_pActivePlayer.player, &state->pos);
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->mode = 4;
            self->timer = 1.0f;
        }
        break;
    case 4: {
        PLAYER *player;

        PLAYER_ShowPlayerAll__Fb(1);
        player = g_pActivePlayer.player;
        player->health -= params->damage;
        if (player->health <= 0.0f) {
            player->health = 0.1f;
        }
        GLOBALVARS_ResetBoltMultiplier__Fv();
        CONTROLLER_SetActiveContext__FUi(2);
        self->mode = 0;
        break;
    }
    }
}
