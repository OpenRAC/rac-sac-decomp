/* CrateHealthVehicle_Update__FP4Mobyf -- 568 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps a health crate of the vehicle levels alive: hides it and drops its power-up while its section
 * is not in play, otherwise makes sure the power-up exists, lets the crate settle on the floor or
 * fall, and refreshes its windows.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    int flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[8];
    unsigned short attributes;              /* 0x0C */
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    u128 r0 = *(const u128 *)&src->left;
    u128 r1 = *(const u128 *)&src->up;
    u128 r2 = *(const u128 *)&src->forward;
    u128 r3 = *(const u128 *)&src->pos;

    *(u128 *)&dst->left = r0;
    *(u128 *)&dst->up = r1;
    *(u128 *)&dst->forward = r2;
    *(u128 *)&dst->pos = r3;
}

extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern void MOBY_Reset__FP4Moby(Moby *moby);
extern int VehicleSection_ClampToFloor__FP4VEC3fT0Pi(VEC3 *pos, float height, VEC3 *normal, int *group);
extern void GU_Fall__FP4VEC3fT0fii(VEC3 *pos, float radius, VEC3 *velocity, float dt, int mask, int flags);

typedef struct CrateHealthVehicleVars {
    WorldGridTransientLink link;            /* 0x00 */
    VEC3 lastPos;                           /* 0x18 */
    Moby *powerup;                          /* 0x24 */
    VEC3 velocity;                          /* 0x28 */
} CrateHealthVehicleVars;

extern const MobyType *g_pPowerupHealthVehicleType;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *PowerupShared_Spawn__FPC8MobyTypeUiPC7MATRIX4(const MobyType *type, unsigned int form, const MATRIX4 *matrix);
extern void PowerupHealthVehicle_SetParent__FP4MobyT0(Moby *moby, Moby *parent);
extern void CrateHealthVehicle_Moved__FP4Moby(Moby *moby);
extern void CrateHealthVehicle_ResetWindows__FP4Moby(Moby *moby);

static __inline__ int GetGroup(const Moby *moby)
{
    return ((const unsigned char *)&moby->classFlags)[3];
}

/* Attributes a crate has in the world grid. */
static __inline__ unsigned int GetCrateAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;

    if (form->solidMesh == 0)
        attributes = plain;
    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (((u32)moby->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
}

void CrateHealthVehicle_Update__FP4Mobyf(Moby *self, float dt)
{
    CrateHealthVehicleVars *vars = self->state;
    unsigned int attributes = GetCrateAttributes(self);

    int inPlay = VehicleSection_IsGroupCollidable__Fi(GetGroup(self));

    if (inPlay)
        self->flags &= ~0x20;
    if (!inPlay) {
        self->flags |= 0x20;
        if (self->mode == 3) {
            MOBY_Reset__FP4Moby(self);
            return;
        }
        attributes |= 8;
        vars->link.attributes = attributes;
        if (vars->powerup != 0) {
            MOBY_DestroyMoby__FP4MobybN21(vars->powerup, 1, 1, 1);
            vars->powerup = 0;
        }
        return;
    }
    if (self->mode == 3) {
        vars->link.attributes = attributes | 8;
        self->flags |= 0x20;
        return;
    }
    vars->link.attributes = attributes;
    if (vars->powerup == 0) {
        vars->powerup = PowerupShared_Spawn__FPC8MobyTypeUiPC7MATRIX4(g_pPowerupHealthVehicleType, 0, &self->matrix);
        PowerupHealthVehicle_SetParent__FP4MobyT0(vars->powerup, self);
    }
    if (self->mode == 0) {
        self->mode = 1;
    } else if (self->mode == 1) {
        vars->link.attributes |= 8;
        if (VehicleSection_ClampToFloor__FP4VEC3fT0Pi(POS(self), 0.2f, 0, 0)) {
            if (POS(self)->y < vars->lastPos.y)
                CrateHealthVehicle_Moved__FP4Moby(self);
        } else {
            GU_Fall__FP4VEC3fT0fii(POS(self), 1.0f, &vars->velocity, 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f), 0x38, 0);
            CrateHealthVehicle_Moved__FP4Moby(self);
        }
        vars->link.attributes &= ~8;
    }
    CrateHealthVehicle_ResetWindows__FP4Moby(self);
    Copy3(&vars->lastPos, POS(self));
}
