/* Level06Box_HandleFloorCollision__FP4Moby -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the box at its next position against the floors below it. On a hit it is
 * set on the floor and stops falling. Returns whether it stands on something.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1CellBridge_Init__FP4Moby.c.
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
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[8];
    unsigned short attributes;      /* 0x0C */
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct JET_Effect {
    char pad_00[0x68];
} JET_Effect;

typedef struct BoxState {
    WorldGridTransientLink link;    /* 0x000 */
    JET_Effect jets[4];             /* 0x018 */
    VEC3 velocity;                  /* 0x1B8 */
    char pad_1C4[4];
    unsigned char size;             /* 0x1C8 */
    unsigned char field_1C9;        /* 0x1C9 */
    char pad_1CA[2];
    float field_1CC;                /* 0x1CC */
} BoxState;

typedef enum Level06BoxCollFilter {
    BOXCOLL_SIDES,
    BOXCOLL_ROOF,
    BOXCOLL_FLOOR
} Level06BoxCollFilter;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[0x28];
} CollSurfaceInfo;

extern const float D_L16_002B95D0[];
extern const float D_L16_002B95E0[];
extern const float D_L16_002B95F0[];

extern float Level06Box_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3T2fii20Level06BoxCollFilteriUib(
    VEC3 *position, CollSurfaceInfo *surface, const VEC3 *center, const VEC3 *extents,
    float radius, int attributes, int excluded, Level06BoxCollFilter filter, int flags,
    unsigned int mask, unsigned char solid);

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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

static __inline__ unsigned char NearlyEqual(float a, float b, float eps)
{
    if (!(__builtin_fabsf(a - b) <= eps)) {
        return 0;
    }
    return 1;
}

int Level06Box_HandleFloorCollision__FP4Moby(Moby *self)
{
    BoxState *state = self->state;
    VEC3 hitPos;
    VEC3 center;
    VEC3 extents;
    CollSurfaceInfo surface;
    float radius;
    float hitRadius;
    float gap = 0.002f;
    int onFloor = 0;

    CopyVector(&center, &self->pos);
    center.x += state->velocity.x;
    center.z += state->velocity.z;
    center.y += D_L16_002B95E0[state->size];
    SetVector(&extents, D_L16_002B95D0[state->size] + gap, D_L16_002B95E0[state->size],
              D_L16_002B95D0[state->size] + gap);
    state->link.attributes = 8;
    radius = D_L16_002B95F0[state->size] + gap + 0.2f;
    hitRadius = Level06Box_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3T2fii20Level06BoxCollFilteriUib(
        &hitPos, &surface, &center, &extents, radius, 0x82E, 0, BOXCOLL_FLOOR, 0, 0, 1);
    if (!NearlyEqual(hitRadius, radius, 0.00001f)) {
        self->pos.y += hitPos.y - (self->pos.y + gap);
        state->velocity.y = 0.0f;
        onFloor = 1;
    }
    state->link.attributes = GetCollisionAttributes(self);
    return onFloor;
}
