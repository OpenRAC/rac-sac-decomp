/* RoboRatchet_Update__FP4Mobyf -- 860 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the giant robot suit at its unscaled size: runs its state machine, or after
 * its defeat hands over to the controller and resets it, and shows its health bar
 * while it is out of its chamber.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    float health;               /* 0x000 */
    char pad_004[0x1C];
    char waitState[0x24];       /* 0x020 */
    char machine[0x14];         /* 0x044 */
    char anim[0xA8];            /* 0x058 */
    signed char healthBar;      /* 0x100 */
    char pad_101[0x03];
    int breakTimer;             /* 0x104 */
} RoboRatchetState;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x38];
    Moby *controller;           /* 0x38 */
    Moby *home;                 /* 0x3C */
} RoboRatchetParams;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    RoboRatchetParams *params;  /* 0x54 */
    RoboRatchetState *state;    /* 0x58 */
    char pad_5C[0x08];
    int flags;                  /* 0x64 */
};

extern int G_levelId;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern float D_L30_002964D0;
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern void Update__12StateMachinef(void *machine, float dt);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void FinalBossFightController_NotifySuitDefeated__FP4Moby(Moby *controller);
extern void FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(void *anim, Moby *moby, unsigned int id);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);
extern int RoboRatchet_IsOutOfChamber__FP4Moby(Moby *self);
extern int HUD3DHEALTHBAR_Add__FPC4VEC3fff(const VEC3 *pos, float health, float max, float size);
extern void HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(unsigned int index, const VEC3 *pos, float health, float max, float size);

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

void RoboRatchet_Update__FP4Mobyf(Moby *self, float dt)
{
    RoboRatchetState *state = self->state;
    RoboRatchetParams *params = self->params;

    Scale((VEC3 *)&self->matrix.row[0], 1.0f / 1.8f);
    Scale((VEC3 *)&self->matrix.row[1], 1.0f / 1.8f);
    Scale((VEC3 *)&self->matrix.row[2], 1.0f / 1.8f);
    state->breakTimer--;
    GU_DamageBreakables__FPC4VEC3fUi((VEC3 *)&self->matrix.row[3], 2.0f, 0);
    if (!(self->flags & 8)) {
        Update__12StateMachinef(state->machine, dt);
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        FinalBossFightController_NotifySuitDefeated__FP4Moby(params->controller);
        CopyMatrix(&self->matrix, &params->home->matrix);
        FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(state->anim, self, 4);
        self->flags &= ~8;
        state->health = ENEMYSTATS_GetHealth__FUiUib(0x8FC03FBE, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
        SetActiveState__12StateMachineP5State(state->machine, state->waitState);
    }
    if (RoboRatchet_IsOutOfChamber__FP4Moby(self)) {
        VEC3 pos;
        MATRIX4 *camera;
        float maxHealth;

        CopyVec3(&pos, (VEC3 *)&self->matrix.row[3]);
        pos.y += 1.0f;
        camera = GetCameraMatrix();
        pos.x += camera->row[0].x * -2.0f;
        pos.z += camera->row[0].z * -2.0f;
        maxHealth = ENEMYSTATS_GetHealth__FUiUib(0x8FC03FBE, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
        if (state->healthBar == -1) {
            state->healthBar = HUD3DHEALTHBAR_Add__FPC4VEC3fff(&pos, state->health, maxHealth, D_L30_002964D0);
        }
        HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(state->healthBar, &pos, state->health, maxHealth, D_L30_002964D0);
    }
    Scale((VEC3 *)&self->matrix.row[0], 1.8f);
    Scale((VEC3 *)&self->matrix.row[1], 1.8f);
    Scale((VEC3 *)&self->matrix.row[2], 1.8f);
}
