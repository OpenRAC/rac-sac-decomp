/* Level08Turret_Init__FP4Moby -- 952 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the ceiling turret up: its alert settings, its place in the world grid, its
 * health and the tilt it starts with. The turret starts disabled when the moby it
 * is linked to is already in mode 2. Returns 0 for a turret without a controller.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct VEC2 {
    float x;                    /* 0x00 */
    float z;                    /* 0x04 */
} VEC2;

struct Moby;
struct Alert_Config;
typedef struct MATRIX4 MATRIX4;

typedef int (*CanSeeHeroFn)(struct Moby *controller, struct Moby *moby, const MATRIX4 *eye,
                            const VEC3 *target, const struct Alert_Config *config, int alerted,
                            unsigned int flags);

typedef struct Alert_Config {
    float angle;                /* 0x00 */
    float range;                /* 0x04 */
    float cosine;               /* 0x08 */
    float nearRange;            /* 0x0C */
    float field_10;             /* 0x10 */
    float field_14;             /* 0x14 */
    float field_18;             /* 0x18 */
    float field_1C;             /* 0x1C */
    float field_20;             /* 0x20 */
    float field_24;             /* 0x24 */
    CanSeeHeroFn canSeeHero;    /* 0x28 */
} Alert_Config;

typedef struct Alert_Data {
    float field_00;             /* 0x00 */
    float field_04;             /* 0x04 */
    VEC2 lastPos;               /* 0x08 */
    int level;                  /* 0x10 */
} Alert_Data;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    struct Moby *owner;                         /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct TurretVars {
    float health;               /* 0x00 */
    char pad_04[4];
    WorldGridTransientLink link; /* 0x08 */
    Alert_Data alert;           /* 0x20 */
    float yawSpeed;             /* 0x34 */
    float yaw;                  /* 0x38 */
    float pitch;                /* 0x3C */
    char pad_40[4];
    float cooldown;             /* 0x44 */
    unsigned char disabled;     /* 0x48 */
    Alert_Config alertConfig;   /* 0x4C */
    int sound;                  /* 0x78 */
    unsigned char hasTarget;    /* 0x7C */
    VEC3 target;                /* 0x80 */
    VEC3 offset;                /* 0x8C */
    float field_98;             /* 0x98 */
    float field_9C;             /* 0x9C */
    float field_A0;             /* 0xA0 */
} TurretVars;

typedef struct TurretParams {
    float range;                /* 0x00 */
    struct Moby *controller;    /* 0x04 */
    struct Moby *link;          /* 0x08 */
    char pad_0C[2];
    unsigned char shortSight;   /* 0x0E */
} TurretParams;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;               /* 0x0C */
    int field_10;               /* 0x10 */
    int field_14;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x43];
    unsigned char category;     /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    TurretParams *params;       /* 0x54 */
    TurretVars *vars;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance; /* 0x76 */
    unsigned char updateDistance; /* 0x77 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern const VEC3 g_zeroVec3;
extern const VEC3 G_LeftVector;
extern const VEC3 G_ZeroVector;
extern int G_levelId;
extern int G_invalidSoundHandle;

extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(void *m, float x, float y, float z,
                                                                  float angle);
extern int Level08Turret_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *controller, Moby *moby, const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config,
    int alerted, unsigned int flags);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 1.0f / 1048576.0f) {
        Copy(out, fallback);
    } else {
        float inv = 1.0f / sqrtf(lengthSquared);

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                                 unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max,
                                                                   attributes);
}

static __inline__ void InitLink(WorldGridTransientLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void AddMoby(WorldGridTransientLink *link, Moby *moby)
{
    VEC3 min;
    VEC3 max;
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes = base | 1;

    if (form->field_0C != 0) {
        attributes = base | 0x81;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner) != 0) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

static __inline__ void CopyXZ(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ void InitAlert(Alert_Data *alert)
{
    alert->level = 0;
    CopyXZ(&alert->lastPos, &g_zeroVec3);
    alert->field_00 = 0.0f;
    alert->field_04 = 0.0f;
}

/* Turns a moby about its right axis, or about the given one if it has none. */
static __inline__ void Tilt(Moby *moby, const VEC3 *fallback, float angle)
{
    VEC3 axis;

    NormalizeOr(&axis, (VEC3 *)&moby->right, fallback);
    VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(moby, axis.x, axis.y, axis.z, angle);
}

int Level08Turret_Init__FP4Moby(Moby *self)
{
    TurretVars *vars = self->vars;
    TurretParams *params = self->params;

    self->drawDistance = 50;
    self->updateDistance = 50;
    vars->alertConfig.angle = 0.0174519997f;
    vars->alertConfig.range = params->range;
    vars->alertConfig.cosine = 0.173648f;
    vars->alertConfig.nearRange = params->range * (params->shortSight ? 0.5f : 0.75f);
    vars->alertConfig.field_10 = 0.0f;
    vars->alertConfig.field_14 = 1.0f;
    vars->alertConfig.field_18 = 8.0f;
    vars->alertConfig.field_1C = 0.0f;
    vars->alertConfig.field_20 = 2.5f;
    vars->alertConfig.field_24 = 1.0f;
    vars->alertConfig.canSeeHero = Level08Turret_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi;

    InitLink(&vars->link, self);
    AddMoby(&vars->link, self);
    if (params->controller == 0) {
        return 0;
    }

    InitAlert(&vars->alert);
    vars->health = ENEMYSTATS_GetHealth__FUiUib(0xC62424EA, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    vars->cooldown = 0.0f;
    vars->yawSpeed = 0.0f;
    vars->yaw = 0.0f;
    vars->pitch = 0.34906587f;
    Tilt(self, &G_LeftVector, 0.34906587f);
    if (params->link != 0 && params->link->mode == 2) {
        vars->disabled = 1;
    } else {
        vars->disabled = 0;
    }
    self->phase = 0;
    vars->sound = G_invalidSoundHandle;
    vars->hasTarget = 0;
    Copy(&vars->target, &G_ZeroVector);
    Copy(&vars->offset, &G_ZeroVector);
    vars->field_98 = 0.0f;
    vars->field_9C = 0.0f;
    vars->field_A0 = 0.0f;
    self->timer = 0.0f;
    return 1;
}
