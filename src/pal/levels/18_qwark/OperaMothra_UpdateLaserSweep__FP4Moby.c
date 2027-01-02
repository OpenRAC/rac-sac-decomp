/* OperaMothra_UpdateLaserSweep__FP4Moby -- 1744 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the laser sweep of the opera moth: the beam shoots out, waits a moment,
 * then sweeps over the floor past the player, hurting the player and what it
 * meets. After three sweeps the attack ends.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaMothra_UpdateMineLaser__FP4Moby.c.
 */

typedef struct VEC2 { float x, z; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Line_Group { char pad_00[0x60]; } Line_Group;

typedef struct MobyCollPrim MobyCollPrim;

typedef struct MobyColl {
    unsigned char primCount;        /* 0x00 */
    char pad_01[3];
    const MobyCollPrim *prims;      /* 0x04 */
} MobyColl;

typedef struct MobyForm {
    char pad_00[0x10];
    const MobyColl *coll;           /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct MothraState {
    float health;                   /* 0x000 */
    char pad_004[0x7C];
    Line_Group lines[2];            /* 0x080 */
    VEC3 laserStart;                /* 0x140 */
    VEC3 laserEnd;                  /* 0x14C */
    VEC3 shootPos;                  /* 0x158 */
    char pad_164[0x1C];
    int laserSound;                 /* 0x180 */
    unsigned char laserActive;      /* 0x184 */
    unsigned char shotCount;        /* 0x185 */
} MothraState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    MothraState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct Player {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_3C[0x224];
    Moby *moby;                     /* 0x260 */
} Player;

typedef struct PlayerRef {
    Player *player;                 /* 0x00 */
} PlayerRef;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct DRAW_RenderContext DRAW_RenderContext;

extern int G_levelId;
extern float g_ob_help_timer;
extern PlayerRef g_pActivePlayer;
extern int G_invalidSoundHandle;
extern const VEC3 D_L18_0024CEE8;

extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int name, unsigned int level, int replay);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *origin, const VEC3 *dir, float length, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int enemy, unsigned int attack, VEC3 *dir, VEC3 *pos, Moby *source);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int layer, void *arg), void *arg);
extern void OperaMothra_FacePlayer__FP4Moby(Moby *self);
extern void OperaMothra_UpdateCamera__FP4Moby(Moby *self);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const DRAW_RenderContext *context, void *arg), void *arg, unsigned int flags);
extern void OperaController_BoundPointTight__FP4VEC3(VEC3 *point);
extern void OperaMothra_RestartLaserSweep__FP4Moby(Moby *self);
extern void OperaMothra_DrawLaserBursts__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *arg);
extern void OperaMothra_FlapWings__FP4Moby(Moby *self);
extern void OperaMothra_DrawStrings__F10DRAW_LayerPv(int layer, void *arg);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

/* Turns an offset in the space of a matrix into a world position. */
static __inline__ void LocalToWorld(VEC3 *out, const MATRIX4 *m, const VEC3 *a)
{
    AddScaled(out, (const VEC3 *)&m->row[3], (const VEC3 *)&m->row[0], a->x);
    AddScaled(out, out, (const VEC3 *)&m->row[1], a->y);
    AddScaled(out, out, (const VEC3 *)&m->row[2], a->z);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void SubtractXZ(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

/* Returns the length the vector had, 0 when it was too short. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.5367432e-07f)
        return 0.0f;
    len = sqrtf(len2);
    inv = 1.0f / len;
    out->x = v->x * inv;
    out->y = v->y * inv;
    out->z = v->z * inv;
    return len;
}

static __inline__ void AddScaledXZ(VEC2 *out, const VEC2 *a, const VEC2 *b, float s)
{
    out->x = a->x + b->x * s;
    out->z = a->z + b->z * s;
}

/* Returns the length the vector had, 0 when it was too short. */
static __inline__ float Normalize2(VEC2 *out, const VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367432e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * v->x;
    out->z = scale * v->z;
    return length;
}

/* Whether a ray meets the collision shapes of a moby. */
static __inline__ unsigned char RayHitsMoby(const VEC3 *origin, const VEC3 *dir, float length, const Moby *moby)
{
    const MobyColl *coll = moby->type->forms[moby->form].coll;

    return MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(origin, dir, length, coll->prims, coll->primCount, &moby->matrix);
}

static __inline__ void RefreshBossBar(const MothraState *state)
{
    HUDBOSSBAR_Refresh__FUiffUc(0x1775, ENEMYSTATS_GetHealth__FUiUib(0x2C8CCAC4, G_levelId, GLOBALVARS_IsInReplayMode__Fv()), state->health, 75);
    g_ob_help_timer = 0.0f;
}

void OperaMothra_UpdateLaserSweep__FP4Moby(Moby *self)
{
    MothraState *state = self->state;

    RefreshBossBar(state);
    OperaMothra_FacePlayer__FP4Moby(self);
    OperaMothra_UpdateCamera__FP4Moby(self);
    LocalToWorld(&state->laserStart, &self->matrix, &D_L18_0024CEE8);
    if (self->phase == 0) {
        VEC3 *end;
        float t;

        self->timer += 1.0f / (0.1f * 25.0f);
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        t = self->timer;
        end = &state->laserEnd;
        end->x = Lerp(state->laserStart.x, state->shootPos.x, t);
        end->y = Lerp(state->laserStart.y, state->shootPos.y, t);
        end->z = Lerp(state->laserStart.z, state->shootPos.z, t);
        if (self->timer >= 1.0f) {
            self->timer = 0.0f;
            self->phase = 1;
        }
    } else if (self->phase == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 0.3f) {
            self->timer = 0.0f;
            self->phase = 2;
        }
    } else if (self->phase == 2) {
        VEC2 toPlayer;
        VEC2 target;
        VEC2 end;
        VEC3 dir;
        CollSurfaceInfo info;
        float distance;
        float length;
        float t;
        VEC3 *laserEnd;

        SubtractXZ(&toPlayer, &g_pActivePlayer.player->pos, (const VEC3 *)&self->matrix.row[3]);
        Normalize2(&toPlayer, &toPlayer);
        target.x = g_pActivePlayer.player->pos.x + toPlayer.x * 5.0f;
        target.z = g_pActivePlayer.player->pos.z + toPlayer.z * 5.0f;
        end.x = target.x - state->shootPos.x;
        end.z = target.z - state->shootPos.z;
        Normalize2(&end, &end);
        AddScaledXZ(&end, &target, &end, 10.0f);
        self->timer += 1.0f / 25.0f;
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        t = self->timer;
        laserEnd = &state->laserEnd;
        laserEnd->x = Lerp(state->shootPos.x, end.x, t);
        laserEnd->z = Lerp(state->shootPos.z, end.z, t);
        OperaController_BoundPointTight__FP4VEC3(laserEnd);
        Subtract(&dir, &state->laserEnd, &state->laserStart);
        length = Normalize(&dir, &dir);
        distance = length;
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &state->laserStart, &dir, length, 0x828, 0, 0, 0) && info.kind == 2)
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(info.moby, 0xFE9B485E, 0xFE9B485E, &dir, &state->laserStart, self);
        if (RayHitsMoby(&state->laserStart, &dir, length, g_pActivePlayer.player->moby))
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(g_pActivePlayer.player->moby, 0xFE9B485E, 0xFE9B485E, &dir, &state->laserStart, self);
        if (self->timer >= 1.0f) {
            state->shotCount++;
            if (state->shotCount >= 3) {
                if (SOUND_IsHandleValid__FUi(state->laserSound)) {
                    SOUND_StopPositionalSound__FUib(state->laserSound, 0);
                    state->laserSound = G_invalidSoundHandle;
                }
                state->laserActive = 0;
                self->timer = 0.0f;
                Line_Stop__FP10Line_Group(&state->lines[0]);
                Line_Stop__FP10Line_Group(&state->lines[1]);
                self->mode = 4;
            } else {
                OperaMothra_RestartLaserSweep__FP4Moby(self);
            }
        }
    }
    if (SOUND_IsHandleValid__FUi(state->laserSound))
        SOUND_SetPosition__FUiPC4VEC3(state->laserSound, &state->laserEnd);
    OperaMothra_FlapWings__FP4Moby(self);
    DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(0x1D, OperaMothra_DrawStrings__F10DRAW_LayerPv, self);
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(OperaMothra_DrawLaserBursts__FPC18DRAW_RenderContextPv, self, 0);
}
