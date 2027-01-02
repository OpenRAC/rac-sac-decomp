/* Lvl04DisguiseCart_Update__FP4Mobyf -- 2596 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets Clank take a random disguise from the cart, turns the camera towards what
 * there is to see while he wears it, puts the cart back when he drops it, and
 * draws the two glowing cards of the cart. As in the retail code, the height of the
 * new facing direction is stored as zero and then stored again negated.
 *
 * Adapted from rac-sac-decomp src/levels/19_foundry/Lvl07PileOfLucre_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct SinCos {
    float sine;                     /* 0x00 */
    float cosine;                   /* 0x04 */
} SinCos;

struct Trigger;

typedef struct DisguiseCartParams {
    struct Trigger *trigger;        /* 0x00 */
    char pad_04[8];
    Moby *target;                   /* 0x0C */
    char pad_10[8];
    float range;                    /* 0x18 */
    Moby *targets;                  /* 0x1C */
} DisguiseCartParams;

typedef struct DisguiseCartState {
    WorldGridTransientLink link;    /* 0x00 */
    int disguise;                   /* 0x18 */
    Moby *prop;                     /* 0x1C */
    float angle;                    /* 0x20 */
    float angle2;                   /* 0x24 */
    SinCos turn;                    /* 0x28 */
    SinCos step;                    /* 0x30 */
} DisguiseCartState;

typedef struct State {
    char pad_00[4];
} State;

typedef struct StateMachine {
    char pad_00[0x204];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0xA78];
    StateMachine states;            /* 0xAB4 */
    char pad_CB8[0x24];
    State disguise;                 /* 0xCDC */
} PLAYER;

typedef struct ClankDisguiseParams {
    char pad_00[0x18];
} ClankDisguiseParams;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const char D_L10_002AB1C0[];
extern const VEC4 D_L10_002AED78[];
extern const ClankDisguiseParams D_L10_002AEDA8[];
extern const unsigned int D_L10_002AEDF0[];
extern unsigned int g_lvl04DisguiseCart_glowCardMat;
extern unsigned int g_lvl04DisguiseCart_glowCardMat2;

extern int rand(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int color, int a, int b);
extern int CLANK_IsDying__FP6PLAYER(PLAYER *player);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger,
                                                        const VEC3 *point);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, char *text2, char *text3, int a);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group,
                                                 int visible);
extern Moby *DisguiseProp_Spawn__FP7MATRIX4Ui(MATRIX4 *matrix, unsigned int id);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void Init__8DisguisePC19ClankDisguiseParamsP4Moby(State *self,
                                                         const ClankDisguiseParams *params,
                                                         Moby *prop);
extern void CAMDRIVER_DisableCenterControl__Fv(void);
extern void CAMDRIVER_DisableActiveCameraMode__Fv(void);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int a, float b,
                                                                 void *instance);
extern void PLAYER_SetUserCam__Fb(int on);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *direction);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(
    const VEC3 *direction, int priority, float weight, int blend);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void CameraFader_Update__FP4Moby(Moby *moby);
extern void DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(
    const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height,
    unsigned int color, float angle);

#define SHOW_HELP(text, id)                                            \
    do {                                                               \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0);      \
    } while (0)

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Set(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes an upright matrix whose forward axis is already set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

/* Unit vector from one point to another; returns the vector. */
static __inline__ const VEC3 *DirectionTo(VEC3 *out, const VEC3 *to, const VEC3 *from)
{
    float inv;

    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
    inv = 1.0f / sqrtf(out->x * out->x + out->y * out->y + out->z * out->z);
    out->x = inv * out->x;
    out->y = inv * out->y;
    out->z = inv * out->z;
    return out;
}

/* Turns the angle that drives the size of the first card by its step. */
static __inline__ void TurnSize(DisguiseCartState *state)
{
    float cosine = state->turn.cosine * state->step.cosine - state->turn.sine * state->step.sine;
    float sine = state->turn.sine * state->step.cosine + state->turn.cosine * state->step.sine;

    state->turn.sine = sine;
    state->turn.cosine = cosine;
}

/* Advances an angle and keeps it within half a turn either way. */
static __inline__ void AdvanceAngle(float *angle, float step)
{
    float next = *angle + step;

    *angle = next - floorf(next * 0.159154937f + 0.5f) * 6.28318548f;
}

/* Puts the player in his disguise state with the disguise he took. */
static __inline__ void PutOnDisguise(PLAYER *player, const ClankDisguiseParams *params, Moby *prop)
{
    SetActiveState__12StateMachineP5State(&player->states, &player->disguise);
    Init__8DisguisePC19ClankDisguiseParamsP4Moby(&player->disguise, params, prop);
}

/* Shows or hides one of the mesh groups of the cart. */
static __inline__ void ShowGroup(Moby *self, int group, int visible)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, group, visible);
}

static __inline__ void FaceCamera(const VEC3 *direction)
{
    CAMDRIVER_SetTargetFacing__FPC4VEC3(direction);
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(direction, 0, 1.0f, 0);
}

/* Follows the player and turns the camera towards the first target in range. */
static __inline__ void UpdateCamera(Moby *self, PLAYER *player, DisguiseCartParams *params)
{
    VEC3 eye;
    Moby *focus;
    Moby *targets;
    float range;

    AddScaled(&eye, &player->pos, &G_UpVector, 0.5f);
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&eye, 1, 0.0f, 0);
    PLAYER_SetUserCam__Fb(1);
    CAMDRIVER_SetCollision__FbN20(0, 1, 1);
    range = params->range * params->range;
    focus = 0;
    targets = params->targets;
    if (targets != 0) {
        unsigned int count = targets->mode;
        unsigned int i;

        for (i = 0; i < count; i++) {
            Moby *target = ((Moby **)targets->params)[i];

            if (target->mode == 2
                && DistanceSquared((const VEC3 *)&target->matrix.pos,
                                   (const VEC3 *)&self->matrix.pos) <= range) {
                focus = target;
                break;
            }
        }
    }
    if (focus == 0 && params->target != 0
        && DistanceSquared((const VEC3 *)&params->target->matrix.pos,
                           (const VEC3 *)&self->matrix.pos) <= range)
        focus = params->target;
    if (focus != 0) {
        VEC3 direction;

        FaceCamera(DirectionTo(&direction, (const VEC3 *)&focus->matrix.pos, &eye));
    }
}

/* Draws the two cards that turn against each other in front of the cart. */
static __inline__ void DrawGlow(Moby *self, DisguiseCartState *state)
{
    VEC3 pos;
    float size;

    AddScaled(&pos, (const VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.up, 0.02f);
    TurnSize(state);
    size = state->turn.sine * 0.5f + 1.75f;
    AdvanceAngle(&state->angle, 0.01f);
    DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&pos, (const VEC3 *)&self->matrix.up,
                                                      g_lvl04DisguiseCart_glowCardMat, size, size,
                                                      0xFFFFFFFF, state->angle);
    AdvanceAngle(&state->angle2, -0.015f);
    AddScaled(&pos, (const VEC3 *)&self->matrix.pos, (const VEC3 *)&self->matrix.up, 0.04f);
    DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&pos, (const VEC3 *)&self->matrix.up,
                                                      g_lvl04DisguiseCart_glowCardMat2,
                                                      1.75f * 0.85f, 1.75f * 0.85f, 0xFFFFFFFF,
                                                      state->angle2);
}

void Lvl04DisguiseCart_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    DisguiseCartParams *params = self->params;
    DisguiseCartState *state = self->state;

    switch (self->mode) {
    case 0:
        if (DistanceSquared((const VEC3 *)&self->matrix.pos, &player->pos) < 121.0f
            && !HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-0xA1))
            SHOW_HELP(D_L10_002AB1C0, -0xA1);
        if (!CLANK_IsDying__FP6PLAYER(player)
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &player->pos)) {
            HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0x79F), 0, 0, 0);
            if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x10) {
                MATRIX4 matrix;

                state->disguise = rand() % 3;
                matrix.forward.y = 0.0f;
                Set(&matrix.forward, -self->matrix.right.x, -matrix.forward.y,
                    -self->matrix.right.z);
                Normalize(&matrix.forward);
                BuildBasis(&matrix, &G_UpVector);
                VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&matrix.pos, &self->matrix,
                                                          &D_L10_002AED78[state->disguise]);
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
                CAMDRIVER_DisableCenterControl__Fv();
                ShowGroup(self, state->disguise + 1, 0);
                state->prop = DisguiseProp_Spawn__FP7MATRIX4Ui(&matrix,
                                                               D_L10_002AEDF0[state->disguise]);
                Unlink(&state->link);
                self->flags |= 0x1000;
                PutOnDisguise(player, &D_L10_002AEDA8[state->disguise], state->prop);
                self->mode = 2;
            }
        }
        break;
    case 2:
        CAMDRIVER_DisableActiveCameraMode__Fv();
        if (CLANK_IsDisguised__FP6PLAYER(player)) {
            HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0x7A0), 0, 0, 0);
            UpdateCamera(self, player, params);
        } else {
            AddTransient(&state->link, GetCollisionAttributes(self) | 0x10);
            self->flags &= ~0x1000;
            if (state->prop != 0)
                MOBY_DestroyMoby__FP4MobybN21(state->prop, 1, 1, 1);
            ShowGroup(self, state->disguise + 1, 1);
            self->mode = 0;
        }
        break;
    }
    CameraFader_Update__FP4Moby(self);
    DrawGlow(self, state);
}
