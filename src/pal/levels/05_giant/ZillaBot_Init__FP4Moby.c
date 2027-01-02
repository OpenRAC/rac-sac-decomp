/* ZillaBot_Init__FP4Moby -- 2280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets the giant robot up: its links, collision entry, health, energy charge, camera
 * matrix, reticle and electric arcs, then its starting place, jump rate and the help
 * messages and skill points of the fight.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaShared_SpawnInWave__FP4Moby.c.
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
    VEC4 left;                      /* 0x00 */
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

struct Moby;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnimCallback)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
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
    unsigned int category = moby->type->category;
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int meshless = (moby->flags & 0x1420) | 1;
    unsigned int attributes = meshless | 0x80;

    if (form->solidMesh == 0)
        attributes = meshless;
    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (category == 1)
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

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Fills the entry in and puts it into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, const Moby *moby,
                                    unsigned int extra)
{
    VEC3 min;
    VEC3 max;
    unsigned int attributes;

    InitTransient(link, moby);
    attributes = GetCollisionAttributes(moby) | extra;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct TriggerLink {
    void *trigger;                  /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct CurveLink {
    void *curve;                    /* 0x00 */
} CurveLink;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float z;                        /* 0x04 */
} VEC2;

typedef struct SOUND_HANDLE {
    int id;                         /* 0x00 */
} SOUND_HANDLE;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct EnergyChargeGroup {
    char pad_00[0x48];
} EnergyChargeGroup;

typedef struct EnergyChargeConfig EnergyChargeConfig;
typedef struct ReticleParams ReticleParams;
typedef struct Electric_Data Electric_Data;
typedef struct PLAYER PLAYER;

typedef struct ZillaBotParams {
    TriggerLink triggers[2];        /* 0x00 */
    CurveLink curve_08;             /* 0x08 */
    CurveLink curve_0C;             /* 0x0C */
    MobyLink spawners[4];           /* 0x10 */
    MobyLink capacitors[3];         /* 0x20 */
    char pad_2C[0xC];
    CurveLink curve_38;             /* 0x38 */
    MobyLink moby_3C;               /* 0x3C */
    MobyLink playerStart;           /* 0x40 */
    MobyLink moby_44;               /* 0x44 */
} ZillaBotParams;

typedef struct ZillaBotState {
    float health;                   /* 0x000 */
    const void *vtable;             /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    Reticle reticle;                /* 0x020 */
    Electric_Data *electrics[3][3]; /* 0x048 */
    EnergyChargeGroup charge;       /* 0x06C */
    VEC3 field_B4;                  /* 0x0B4 */
    char pad_C0[0x5C];
    VEC2 turn;                      /* 0x11C */
    char pad_124[0x10];
    VEC3 startPos;                  /* 0x134 */
    float baseHeight;               /* 0x140 */
    float field_144;                /* 0x144 */
    float field_148;                /* 0x148 */
    float field_14C;                /* 0x14C */
    float field_150;                /* 0x150 */
    float field_154;                /* 0x154 */
    float field_158;                /* 0x158 */
    float field_15C;                /* 0x15C */
    float maxHealth;                /* 0x160 */
    float healthScale;              /* 0x164 */
    int field_168[4];               /* 0x168 */
    int field_178;                  /* 0x178 */
    Moby *destroyedCapacitor;       /* 0x17C */
    void *target;                   /* 0x180 */
    int field_184;                  /* 0x184 */
    int field_188;                  /* 0x188 */
    char pad_18C[4];
    SOUND_HANDLE sound_190;         /* 0x190 */
    SOUND_HANDLE sound_194;         /* 0x194 */
    int field_198;                  /* 0x198 */
    unsigned char location;         /* 0x19C */
    unsigned char relocating;       /* 0x19D */
    unsigned char field_19E;        /* 0x19E */
    char pad_19F;
    unsigned char field_1A0;        /* 0x1A0 */
    unsigned char field_1A1;        /* 0x1A1 */
    unsigned char field_1A2;        /* 0x1A2 */
    unsigned char field_1A3;        /* 0x1A3 */
    char pad_1A4;
    unsigned char capacitorsLeft;   /* 0x1A5 */
    unsigned char field_1A6;        /* 0x1A6 */
    unsigned char nextMode;         /* 0x1A7 */
    char pad_1A8;
    unsigned char field_1A9;        /* 0x1A9 */
    unsigned char field_1AA;        /* 0x1AA */
    unsigned char field_1AB;        /* 0x1AB */
    unsigned char field_1AC;        /* 0x1AC */
    unsigned char field_1AD;        /* 0x1AD */
    char pad_1AE;
    unsigned char field_1AF;        /* 0x1AF */
    unsigned char field_1B0;        /* 0x1B0 */
    char pad_1B1[3];
    int field_1B4;                  /* 0x1B4 */
} ZillaBotState;

typedef struct HelpMessage {
    const char *text;               /* 0x00 */
    int id;                         /* 0x04 */
    unsigned int flags;             /* 0x08 */
    unsigned char field_0C;         /* 0x0C */
    unsigned char field_0D;         /* 0x0D */
} HelpMessage;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char failed;           /* 0x08 */
    char pad_09[3];
    unsigned char active;           /* 0x0C */
} SkillPointTempData;

/* One tuning value of the robot. */
typedef struct ZillaBotSetting {
    int value;                      /* 0x00 */
} ZillaBotSetting;

extern const char _vt$12EnemyContent[];
extern const VEC3 G_UpVector;
extern const VEC3 g_zeroVec3;
extern const VEC4 g_zeroVec4;
extern SOUND_HANDLE G_invalidSoundHandle;
extern int G_levelId;
extern PLAYER *g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern Moby *D_L05_00203554;
extern ZillaBotSetting D_L05_0020355C;
extern unsigned char D_L05_00203560;
extern float D_L05_00203568;
extern float D_L05_0020356C;
extern const ReticleParams D_L05_00203570;
extern unsigned char D_L05_0020362C;
extern const float D_L05_00238E38[];
extern const VEC3 D_L05_00238E50;
extern const VEC3 D_L05_00238EC8;
extern const EnergyChargeConfig D_L05_00238F68;
extern const HelpMessage D_L05_00239058[];
extern unsigned char D_L05_002A46AD;
extern MATRIX4 D_L05_00337510;

extern float sqrtf(float x);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(
    EnergyChargeGroup *group, const EnergyChargeConfig *config, int count);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(
    Reticle *reticle, int type, unsigned int a, unsigned int b, const ReticleParams *params);
extern Electric_Data *Electric_GetPooledData__Fv(void);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void CAMDRIVER_Reset__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void ZillaBot_PostAnimCallback__FP4Moby(Moby *moby);
extern int LEVEL_GetDifficulty__Fv(void);
extern void BOLTACTOR_EnableBoltSpews__Fb(int enable);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ ZillaBotState *Construct(ZillaBotState *state)
{
    if (state != 0) {
        state->field_1B4 = 0;
        state->vtable = _vt$12EnemyContent;
    }
    return state;
}

static __inline__ void ForgetHelp(const HelpMessage *help)
{
    HUDHELP_ForgetHelpWasShown__Fi(help->id);
}

static __inline__ int StartsAtPhaseTwo(void)
{
    return D_L05_00203560;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_CopyFlat(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void VEC_CopyPlace(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void VEC_Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* out = a + b * scale */
static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void VEC_Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void VEC_Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        VEC_Scale(v, 1.0f / sqrtf(square));
    }
}

/* Builds the matrix of a camera that looks from its position at a point. */
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    VEC_Sub((VEC3 *)&m->forward, target, (VEC3 *)&m->pos);
    VEC_Normalize((VEC3 *)&m->forward);
    m->forward.w = 0.0f;
    VEC_Cross((VEC3 *)&m->left, up, (VEC3 *)&m->forward);
    m->left.w = 0.0f;
    VEC_Normalize((VEC3 *)&m->left);
    VEC_Cross((VEC3 *)&m->up, (VEC3 *)&m->forward, (VEC3 *)&m->left);
    m->up.w = 0.0f;
}

/* Places the camera of the robot's close-up in front of it, looking at its chest. */
static __inline__ void SetupCamera(const Moby *self)
{
    VEC4 target;

    VEC_AddScaled((VEC3 *)&D_L05_00337510.pos, (const VEC3 *)&self->matrix.pos,
                  (const VEC3 *)&self->matrix.up, D_L05_00238E50.y);
    VEC_AddScaled((VEC3 *)&D_L05_00337510.pos, (const VEC3 *)&D_L05_00337510.pos,
                  (const VEC3 *)&self->matrix.forward, D_L05_00238E50.z);
    VEC_Copy4(&target, &self->matrix.pos);
    target.y += 1.5f;
    LookAt(&D_L05_00337510, (const VEC3 *)&target, &G_UpVector);
}

int ZillaBot_Init__FP4Moby(Moby *self)
{
    ZillaBotState *state = self->state;
    ZillaBotParams *params = self->params;

    state = Construct(state);
    D_L05_00203554 = self;

    {
        unsigned int i;

        for (i = 0; i < 2; i++)
            MOBY_InitTriggerLink__FP11TriggerLink(&params->triggers[i]);
    }
    {
        unsigned int i;

        for (i = 0; i < 4; i++)
            MOBY_InitMobyLink__FP8MobyLinkb(&params->spawners[i], 0);
    }
    {
        unsigned int i;

        for (i = 0; i < 3; i++)
            MOBY_InitMobyLink__FP8MobyLinkb(&params->capacitors[i], 0);
    }
    MOBY_InitCurveLink__FP9CurveLink(&params->curve_08);
    MOBY_InitCurveLink__FP9CurveLink(&params->curve_0C);
    MOBY_InitCurveLink__FP9CurveLink(&params->curve_38);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_3C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->playerStart, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_44, 0);

    AddTransient(&state->link, self, 0x1010);

    state->health = state->maxHealth = ENEMYSTATS_GetHealth__FUiUib(0xDE9FDF43, G_levelId,
                                                                    GLOBALVARS_IsInReplayMode__Fv());
    state->healthScale = 1.0f / state->maxHealth;
    VEC_CopyFlat(&state->turn, &g_zeroVec3);
    VEC_Copy(&state->startPos, &g_zeroVec3);
    VEC_Copy(&state->field_B4, (const VEC3 *)&g_zeroVec4);
    state->baseHeight = 0.0f;
    state->location = 0;
    state->field_19E = 0;
    state->field_1A0 = 0;
    state->field_1A1 = 0;
    state->field_144 = 0.0f;
    state->field_148 = 0.0f;
    state->field_1A2 = 0;
    state->field_14C = 0.0f;
    state->field_158 = 0.0f;
    state->field_150 = 0.0f;
    state->field_154 = 0.0f;
    state->field_15C = 0.0f;
    state->field_1A3 = 0;
    state->field_178 = 0;
    state->capacitorsLeft = 3;
    state->destroyedCapacitor = 0;
    state->nextMode = 0;
    state->target = 0;
    state->field_1A6 = 0;
    state->field_1A9 = 0;
    state->field_1AA = 0;
    state->field_1AB = 0;
    state->field_184 = 0;
    state->field_1AC = 0;
    state->field_188 = 0;
    state->field_1AD = 0;
    state->sound_190 = G_invalidSoundHandle;
    state->field_1AF = 0;
    state->field_198 = 0;
    state->sound_194 = G_invalidSoundHandle;
    state->field_1B0 = 0;
    EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(
        &state->charge, &D_L05_00238F68, D_L05_0020355C.value);

    SetupCamera(self);

    self->phase = 0;
    self->flags |= 0x40000;
    self->anim->postAnimCallback = ZillaBot_PostAnimCallback__FP4Moby;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&state->reticle, 7, 0x3D, 0x3E,
                                                               &D_L05_00203570);
    {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            unsigned int j;

            for (j = 0; j < 3; j++)
                state->electrics[i][j] = Electric_GetPooledData__Fv();
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 4; i++)
            state->field_168[i] = 0;
    }

    if (StartsAtPhaseTwo()) {
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &params->playerStart.moby->matrix);
        self->mode = 14;
        state->location = 1;
        state->field_19E = 1;
        VEC_CopyPlace((VEC3 *)&self->matrix.pos, &D_L05_00238EC8);
        self->matrix.pos.y = D_L05_00238E38[state->location] + 7.5f + 10.0f;
        CAMDRIVER_Reset__Fv();
        self->phase = 0;
        state->health = state->maxHealth * 0.575f;
    } else {
        CONTROLLER_SetActiveContext__FUi(0);
        MOBY_SnapMobyAnim__FP4MobyUif(self, 10, 0.0f);
    }

    D_L05_00203568 = 1.0f / ((D_L05_0020356C + LEVEL_GetDifficulty__Fv() * 0.25f) * 25.0f);
    BOLTACTOR_EnableBoltSpews__Fb(0);
    {
        unsigned int i;

        for (i = 0; i < 6; i++)
            ForgetHelp(&D_L05_00239058[i]);
    }
    HUDHELP_ForgetHelpWasShown__Fi(-0x1BA);
    HUDHELP_ForgetHelpWasShown__Fi(-0xC);
    state->field_1B4 = 0;
    if (!GLOBAL_GetFlagBit__FUiUc(0x19, 3)) {
        g_skillPointTempData.active = 1;
        g_skillPointTempData.failed = 0;
    }
    if (!GLOBAL_GetFlagBit__FUiUc(0x19, 4))
        D_L05_002A46AD = 1;
    D_L05_0020362C = 0;
    return 1;
}
