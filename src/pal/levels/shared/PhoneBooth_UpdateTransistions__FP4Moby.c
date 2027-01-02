/* PhoneBooth_UpdateTransistions__FP4Moby -- 2940 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the phone booth's sequence: the player walks in, the booth flashes, the
 * player sinks, the vendor opens, then the player rises, walks out and gets the
 * controls back. When the flash ends, the original reads the timer again right after
 * clearing it and passes it as the start time of the next animation.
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

struct PhoneBoothState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct PhoneBoothState *state;  /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x4];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct PhoneBoothState {
    WorldGridIntersectResult link;  /* 0x00 */
    MATRIX4 camera;                 /* 0x08 */
    float playerHeight;             /* 0x48 */
    unsigned char skip;             /* 0x4C */
} PhoneBoothState;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    char pad_00[0xD8];
} StateMachine;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x8];
    int vehicle;                    /* 0x26C */
    char pad_270[0x844];
    StateMachine states;            /* 0xAB4 */
    State stateNormal;              /* 0xB8C */
    char pad_B90[0x128];
    State stateIdle;                /* 0xCB8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern WorldGrid G_dynaGrid[];

extern float sqrtf(float x);
extern int rand(void);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, unsigned int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC4 *position);
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(int mode, unsigned char a, int b);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern float *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void PhoneBooth_VendorCB__FPv(void *arg);
extern void SCRNVENDOR_SetCallback__FPFPv_vPv(void *fn, void *arg);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

static __inline__ const VEC4 *GetForward(const MATRIX4 *m)
{
    return &m->forward;
}

/* Completes an upright matrix from its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, GetForward(m));
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ float DistanceSquared(const VEC4 *a, const VEC4 *b)
{
    VEC3 delta;

    Subtract(&delta, a, b);
    return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
}

static __inline__ int Random(int range)
{
    return rand() % range;
}

static __inline__ unsigned int SetGreen(unsigned int color, int green)
{
    return (color & 0xFFFF00FF) | (green << 8);
}

/* Puts the player in front of the booth, looking at it. */
static __inline__ void PlacePlayerFacingBooth(const Moby *booth)
{
    MATRIX4 m;

    Negate(&m.forward, &booth->matrix.forward);
    m.forward.w = 0.0f;
    BuildBasis(&m, &G_UpVector);
    AddScaled(&m.pos, &booth->matrix.pos, &booth->matrix.forward, 1.5f);
    m.pos.w = 1.0f;
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &m);
}

/* Puts the player in front of the booth, looking away from it. */
static __inline__ void PlacePlayerLeavingBooth(const Moby *booth)
{
    MATRIX4 m;

    Copy3(&m.forward, &booth->matrix.forward);
    m.forward.w = 0.0f;
    BuildBasis(&m, &G_UpVector);
    AddScaled(&m.pos, &booth->matrix.pos, &booth->matrix.forward, 1.5f);
    m.pos.w = 1.0f;
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &m);
}

static __inline__ void MovePlayer(PLAYER *player, const VEC4 *direction, float distance)
{
    AddScaled(&player->matrix.pos, &player->matrix.pos, direction, distance);
    PLAYER_SetPosition__FPC4VEC3(&player->matrix.pos);
}

static __inline__ void ResetPlayerState(PLAYER *player)
{
    SetActiveState__12StateMachineP5State(&player->states, 0);
    SetActiveState__12StateMachineP5State(&player->states, &player->stateNormal);
}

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
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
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

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC4 min;
    VEC4 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby((VEC3 *)&min, (VEC3 *)&max, link->owner))
        InsertStatic(link, (VEC3 *)&min, (VEC3 *)&max, attributes,
                     SelectGrid((VEC3 *)&min, (VEC3 *)&max));
}

static __inline__ void Release(WorldGrid *grid, unsigned short *cell)
{
    if (*cell != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *cell);
        *cell = 0xFFFF;
    }
}

void PhoneBooth_UpdateTransistions__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    PhoneBoothState *state = self->state;
    Moby *playerMoby = player->moby;

    switch (self->mode) {
    case 1:
        g_pActivePlayer->vehicle = 1;
        MOBY_SetEnemyCanUpdate__Fb(0);
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &state->camera);
        Release(&G_dynaGrid[state->link.grid], &state->link.cell);
        SetActiveState__12StateMachineP5State(&g_pActivePlayer->states, &g_pActivePlayer->stateIdle);
        CONTROLLER_SetActiveContext__FUi(0x1000);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(playerMoby, 1, 0.125f, 0, 1, 0.0f);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
        PlacePlayerFacingBooth(self);
        self->mode = 2;
        break;

    case 2:
        g_pActivePlayer->vehicle = 1;
        MovePlayer(player, &player->matrix.forward, 0.04f);
        if (DistanceSquared(&self->matrix.pos, &player->matrix.pos) < 0.08f || state->skip) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            self->mode = 3;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(playerMoby, 0, 0.125f, 0, 1, 0.0f);
            self->timer = 0.0f;
        }
        break;

    case 3: {
        int red;

        g_pActivePlayer->vehicle = 1;
        red = Random(255);
        self->color = SetGreen(red | 0xFF000000, 255 - red);
        self->timer += 1.0f / 30.0f;
        if (self->timer > 1.0f || state->skip) {
            self->mode = 4;
            self->color = 0xFF00FF00;
            self->timer = 0.0f;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, self->timer);
        }
        break;
    }

    case 4:
        g_pActivePlayer->vehicle = 1;
        self->timer += 0.1f;
        if (self->timer > 1.0f || state->skip) {
            state->playerHeight = player->matrix.pos.y;
            self->mode = 5;
        }
        break;

    case 5:
        g_pActivePlayer->vehicle = 1;
        MovePlayer(player, &player->matrix.up, -2.5f * (1.0f / 25.0f));
        if (player->matrix.pos.y < state->playerHeight - 0.6f || state->skip) {
            self->mode = 6;
        }
        break;

    case 6:
        SCRNVENDOR_SetCallback__FPFPv_vPv(PhoneBooth_VendorCB__FPv, self);
        PAUSEMODE_SetPauseMode__FUibT1(8, 0, 0);
        break;

    case 7:
        g_pActivePlayer->vehicle = 1;
        MovePlayer(player, &player->matrix.up, 2.5f * (1.0f / 25.0f));
        if (player->matrix.pos.y >= state->playerHeight || state->skip) {
            player->matrix.pos.y = state->playerHeight;
            PLAYER_SetPosition__FPC4VEC3(&player->matrix.pos);
            self->mode = 8;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(playerMoby, 1, 0.125f, 0, 1, 0.0f);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            self->timer = 0.4f;
        }
        break;

    case 8:
        g_pActivePlayer->vehicle = 1;
        self->timer -= 1.0f / 30.0f;
        if (self->timer > 0.0f) {
            break;
        }
        MovePlayer(player, &player->matrix.forward, 0.04f);
        if (DistanceSquared(&self->matrix.pos, &player->matrix.pos) > 1.5f || state->skip) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            self->mode = 9;
            MOBY_SnapMobyAnim__FP4MobyUif(playerMoby, 0, 0.0f);
        }
        break;

    case 9:
        g_pActivePlayer->vehicle = 1;
        AddStatic(&state->link, GetCollisionAttributes(self) | 0x10);
        ResetPlayerState(g_pActivePlayer);
        CONTROLLER_SetActiveContext__FUi(2);
        self->mode = 0;
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
        PlacePlayerLeavingBooth(self);
        GLOBAL_SetFlag__FUiUcUc(0xB7, 1, 0xFF);
        MOBY_SetEnemyCanUpdate__Fb(1);
        break;
    }
}
