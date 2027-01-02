/* HideObject_Update__FP4Mobyf -- 1764 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a hiding object: draws its two turning glow cards and offers the prompt while
 * it is free, puts the player into its disguise when the button is pressed, and
 * lets the player out again.
 * When the player leaves, the original tests the first prop again inside its own
 * test.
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
    VEC4 row[4];                    /* 0x00 */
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
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    struct State *active;           /* 0x04 */
    char pad_08[0xEC];
} StateMachine;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct AnimTranslator {
    char pad_00[4];
} AnimTranslator;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 position;                  /* 0x030 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[4];
    int flags_268;                  /* 0x268 */
    char pad_26C[0x150];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0x2EC];
    int flags_6AC;                  /* 0x6AC */
    char pad_6B0[0x3FC];
    void *damageOverride;           /* 0xAAC */
    char pad_AB0[4];
    StateMachine machine;           /* 0xAB4 */
    State state_BA8;                /* 0xBA8 */
    char pad_BB4[0x88];
    State state_C3C;                /* 0xC3C */
    State state_C48;                /* 0xC48 */
    State state_C54;                /* 0xC54 */
    char pad_C60[0x58];
    State hidden;                   /* 0xCB8 */
    char pad_CC4[0x3C];
    State state_D00;                /* 0xD00 */
    char pad_D0C[0x448];
    AnimTranslator translator;      /* 0x1154 */
} PLAYER;

/* An object's own entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00 */
    char pad_02;
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct HideObjectConfig {
    char pad_00[4];
    VEC3 offset;                    /* 0x04 */
    unsigned int enterAnims[3];     /* 0x10 */
    unsigned int exitAnims[3];      /* 0x1C */
    int variantCount;               /* 0x28 */
    unsigned int propTypes[2];      /* 0x2C */
    unsigned short drawFlags;       /* 0x34 */
    char pad_36[2];
    int promptText;                 /* 0x38 */
    float hideTime;                 /* 0x3C */
} HideObjectConfig;

typedef struct HideObjectState {
    WorldGridIntersectResult link;  /* 0x00 */
    const HideObjectConfig *config; /* 0x08 */
    Moby *props[2];                 /* 0x0C */
    float angle1;                   /* 0x14 */
    float angle2;                   /* 0x18 */
    float pulseSin;                 /* 0x1C */
    float pulseCos;                 /* 0x20 */
    float stepSin;                  /* 0x24 */
    float stepCos;                  /* 0x28 */
    int variant;                    /* 0x2C */
} HideObjectState;

typedef struct HideObjectParams {
    void *trigger;                  /* 0x00 */
    float cameraHeight;             /* 0x04 */
    float cameraDistance;           /* 0x08 */
} HideObjectParams;

typedef struct MaterialHandle {
    unsigned int id;                /* 0x00 */
} MaterialHandle;

/* The object the player hides in, if any. */
typedef struct HiddenPlayer {
    Moby *object;                   /* 0x00 */
} HiddenPlayer;

extern PLAYER *g_pActivePlayer;
extern HiddenPlayer D_L01_0026BB7C;
extern MaterialHandle g_hoGlowCardMat;
extern MaterialHandle g_hoGlowCardMat2;
extern WorldGrid G_dynaGrid[];
extern float floorf(float x);
extern int rand(void);
extern int Alert_IsPlayerEngaged__Fv(void);
extern void *DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *position, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color, float angle);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, int a, int b, int c);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern Moby *DisguiseProp_Spawn__FP7MATRIX4Ui(MATRIX4 *matrix, unsigned int type);
extern void HideObject_DamageOverride__FP6PLAYERPfP14MobyDamageTypeP18MobyDamageStrengthPC4VEC4T4P4Moby();
extern void CAMDRIVER_DisableActiveCameraMode__Fv(void);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void HideObject_End__FP4Moby(Moby *moby);

static __inline__ void CopyMatrix(MATRIX4 *to, const MATRIX4 *from)
{
    to->row[2].x = from->row[2].x;
    to->row[2].y = from->row[2].y;
    to->row[2].z = from->row[2].z;
    to->row[2].w = from->row[2].w;
    to->row[0].x = from->row[0].x;
    to->row[0].y = from->row[0].y;
    to->row[0].z = from->row[0].z;
    to->row[0].w = from->row[0].w;
    to->row[1].x = from->row[1].x;
    to->row[1].y = from->row[1].y;
    to->row[1].z = from->row[1].z;
    to->row[1].w = from->row[1].w;
    to->row[3].x = from->row[3].x;
    to->row[3].y = from->row[3].y;
    to->row[3].z = from->row[3].z;
    to->row[3].w = from->row[3].w;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

/* Brings an angle into the range of half a turn to either side. */
static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ int RandomIndex(int count)
{
    return (int)((float)rand() * 4.65661287e-10f * (float)count);
}

static __inline__ void ReleaseBounded(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->handle);
        link->handle = 0xFFFF;
    }
}

static __inline__ const State *GetActiveState(const StateMachine *machine)
{
    return machine->active;
}

static __inline__ int IsPlayerBusy(const PLAYER *player)
{
    const State *active = GetActiveState(&player->machine);
    unsigned char busy = 0;

    if (active == &player->state_C3C || active == &player->state_BA8 || active == &player->state_C48
        || active == &player->state_C54 || active == &player->state_D00)
        busy = 1;
    return busy;
}

static __inline__ void SnapPlayerAnim(PLAYER *player, unsigned int anim)
{
    player->anim = anim;
    MOBY_SnapMobyAnim__FP4MobyUif(player->moby, anim, 0.0f);
}

static __inline__ void PlaceMatrix(MATRIX4 *matrix, const Moby *moby, const VEC3 *offset)
{
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&matrix->row[3], &moby->matrix, offset);
}

static __inline__ void PlacePlayer(const MATRIX4 *matrix)
{
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, matrix);
}

/* Creates a disguise prop at the player's place, in its first pose. */
static __inline__ void SpawnProp(Moby **prop, MATRIX4 *matrix, unsigned int type)
{
    *prop = DisguiseProp_Spawn__FP7MATRIX4Ui(matrix, type);
    if (*prop != 0)
        MOBY_SnapMobyAnim__FP4MobyUif(*prop, 0, 0.0f);
}

void HideObject_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    HideObjectParams *params = self->params;
    HideObjectState *state = self->state;

    switch (self->mode) {
    case 0:
        if (!(unsigned char)IsPlayerBusy(player) && !Alert_IsPlayerEngaged__Fv()) {
            VEC3 position;
            float cosine;
            float size;

            AddScaled(&position, &self->matrix.row[3], &self->matrix.row[1], 0.02f);
            cosine = state->pulseCos * state->stepCos - state->pulseSin * state->stepSin;
            state->pulseSin = state->pulseSin * state->stepCos + state->pulseCos * state->stepSin;
            state->pulseCos = cosine;
            size = state->pulseSin * 0.5f + 1.75f;
            state->angle1 = WrapAngle(state->angle1 + 0.01f);
            DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&position, (const VEC3 *)&self->matrix.row[1],
                g_hoGlowCardMat.id, size, size, 0xFFFFFFFF, state->angle1);
            state->angle2 = WrapAngle(state->angle2 + -0.015f);
            AddScaled(&position, &self->matrix.row[3], &self->matrix.row[1], 0.04f);
            DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&position, (const VEC3 *)&self->matrix.row[1],
                g_hoGlowCardMat2.id, 1.75f * 0.85f, 1.75f * 0.85f, 0xFFFFFFFF, state->angle2);

            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &player->position)
                && !(unsigned char)FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
                HUD_PromptShow__FiPcN21i(0, GetStr__Fi(state->config->promptText), 0, 0, 0);
                if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x10) {
                    const HideObjectConfig *config;
                    MATRIX4 matrix;

                    SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x14);
                    D_L01_0026BB7C.object = self;
                    config = state->config;
                    CopyMatrix(&matrix, &self->matrix);
                    PlaceMatrix(&matrix, self, &state->config->offset);
                    PlacePlayer(&matrix);
                    ReleaseBounded(&G_dynaGrid[state->link.grid], &state->link);
                    state->variant = RandomIndex(config->variantCount);
                    self->mode = 1;
                    player->flags_6AC |= 0x20;
                    if (FIRSTPERSON_IsActive__FP6PLAYER(player))
                        FIRSTPERSON_ExitState__FP6PLAYERb(player, 1);
                    SetActiveState__12StateMachineP5State(&player->machine, &player->hidden);
                    SnapPlayerAnim(player, config->enterAnims[state->variant]);
                    AnimTranslator_Start__FP14AnimTranslatorb(&player->translator, 1);
                    if (config->propTypes[0] != 0)
                        SpawnProp(&state->props[0], &matrix, config->propTypes[0]);
                    if (config->propTypes[1] != 0)
                        SpawnProp(&state->props[1], &matrix, config->propTypes[1]);
                    self->drawFlags = config->drawFlags;
                    player->damageOverride = HideObject_DamageOverride__FP6PLAYERPfP14MobyDamageTypeP18MobyDamageStrengthPC4VEC4T4P4Moby;
                }
            }
        }
        break;
    case 1:
        CAMDRIVER_DisableActiveCameraMode__Fv();
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(params->cameraHeight, 10, 1.0f, 3);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(params->cameraDistance, 10, 1.0f, 3);
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x14);
        if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= state->config->hideTime)
            player->flags_268 |= 2;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            self->mode = 2;
            player->flags_268 |= 2;
        }
        break;
    case 2:
        CAMDRIVER_DisableActiveCameraMode__Fv();
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x14);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(params->cameraHeight, 10, 1.0f, 3);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(params->cameraDistance, 10, 1.0f, 3);
        HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0xA61), 0, 0, 0);
        if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x10) {
            SnapPlayerAnim(player, state->config->exitAnims[state->variant]);
            AnimTranslator_Start__FP14AnimTranslatorb(&player->translator, 1);
            self->mode = 3;
            if (state->props[0] != 0) {
                MOBY_SnapMobyAnim__FP4MobyUif(state->props[0], 0, 0.0f);
                if (state->props[0] != 0)
                    MOBY_SnapMobyAnim__FP4MobyUif(state->props[0], 1, 0.0f);
                if (state->props[1] != 0)
                    MOBY_SnapMobyAnim__FP4MobyUif(state->props[1], 1, 0.0f);
            }
        }
        break;
    case 3:
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x14);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1))
            HideObject_End__FP4Moby(self);
        break;
    }
}
