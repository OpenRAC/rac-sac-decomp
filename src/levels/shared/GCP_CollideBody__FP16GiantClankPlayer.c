/* GCP_CollideBody__FP16GiantClankPlayer -- 1580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collides Giant Clank's body: breaks the buildings that he touches, then pushes him out of the
 * world in two steps. After a push he does not walk into the surface any more, but along it.
 *
 * One vector of the second half is declared and never used: it leaves only its place in the stack
 * frame, between the contact point and the push.
 *
 * As in the retail code, the height part of the direction of the push is stored and never read.
 */

typedef unsigned int u32;

typedef struct VEC2 {
    float x, y;
} VEC2;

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
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;                    /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char grid;                     /* 0x03 */
    const Moby *owner;                      /* 0x04 */
} WorldGridIntersectResult;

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

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern float sqrtf(float x);

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float LengthSq3(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    float f0C;                              /* 0x0C */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, VEC3 *contact, VEC3 *push, VEC3 *delta, float *distance, CollSurfaceInfo *surface,
    const VEC3 *pos, float radius, int a, int b, int c, unsigned int mask, unsigned char flag);

#define POS(m) ((VEC3 *)&(m)->matrix.pos)

static __inline__ float Dot3(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

typedef struct GiantClankPlayer {
    char pad_000[0xAC];
    VEC3 offset;                            /* 0xAC */
    char pad_0B8[0x260 - 0xB8];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xA94 - 0x264];
    WorldGridTransientLink link;            /* 0xA94 */
    char pad_AAC[0xAC0 - 0xAAC];
    VEC3 up;                                /* 0xAC0 */
    char pad_ACC[0xAE8 - 0xACC];
    float height;                           /* 0xAE8 */
    unsigned char dashing;                  /* 0xAEC */
    char pad_AED[0xB50 - 0xAED];
    VEC2 walk;                              /* 0xB50 */
    float walkSpeed;                        /* 0xB58 */
    char pad_B5C[0xBB0 - 0xB5C];
    VEC3 lastPosition;                      /* 0xBB0 */
} GiantClankPlayer;

typedef struct BodyForm {
    char pad_00[0x14];
    const void *mesh;                       /* 0x14 */
    char pad_18[0x34 - 0x18];
} BodyForm;

typedef struct BodyType {
    char pad_00[4];
    BodyForm *forms;                        /* 0x04 */
    char pad_08[0x20 - 0x08];
    int (*hit)(Moby *moby, int kind, float damage, int strength, int a, int b, Moby *source); /* 0x20 */
} BodyType;

#define BODY(m) ((const BodyType *)(m)->type)

extern int G_levelId[];

extern const WorldGridIntersectResult **g_dynaGridResults;

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **out, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int mask, int flags);

extern void *BREAKABLE_GetFromGridLink__FPC24WorldGridIntersectResult(const WorldGridIntersectResult *result);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC3 *pos, float radius, const void *mesh, const MATRIX4 *matrix);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SetBox(VEC3 *min, VEC3 *max, const VEC3 *center, float radius)
{
    min->x = center->x - radius;
    min->y = center->y - radius;
    min->z = center->z - radius;
    max->x = center->x + radius;
    max->y = center->y + radius;
    max->z = center->z + radius;
}

static __inline__ void ScaleBy(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SubScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x -= v->x * scale;
    out->y -= v->y * scale;
    out->z -= v->z * scale;
}

static __inline__ void MoveBy(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ int Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSq = LengthSq3(v);
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-7f)
        return 0;
    length = Sqrt(lengthSq);
    scale = 1.0f / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ int IsZero(float value, float tolerance)
{
    return __builtin_fabsf(value) <= tolerance;
}

static __inline__ float Length2(const VEC2 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y);
}

static __inline__ const WorldGridIntersectResult **CollectLinks(const VEC3 *min, const VEC3 *max, int mask, int flags)
{
    const WorldGridIntersectResult **out = g_dynaGridResults;
    const WorldGrid *grid = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(out, grid, min, max, mask, flags);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out;
}

static __inline__ const WorldGridIntersectResult **CollectLinksInSphere(const VEC3 *center, float radius, int mask, int flags)
{
    VEC3 min;
    VEC3 max;

    SetBox(&min, &max, center, radius);
    return CollectLinks(&min, &max, mask, flags);
}

static __inline__ unsigned char IsBreakable(const WorldGridIntersectResult *link)
{
    return BREAKABLE_GetFromGridLink__FPC24WorldGridIntersectResult(link) != 0;
}

static __inline__ void StartMove(WorldGridTransientLink *link)
{
    link->attributes |= 8;
}

static __inline__ void EndMove(WorldGridTransientLink *link)
{
    link->attributes &= ~8;
}

/* Takes the walk into the surface away and gives the stated share of it back along the rest of the walk. */
static __inline__ void SlideWalk(VEC2 *walk, const VEC3 *normal, float share)
{
    float into = -(normal->x * walk->x + normal->z * walk->y);
    float zero = 0.0f;
    float stop = *Max(&into, &zero);
    float speed;

    walk->x += normal->x * stop;
    walk->y += normal->z * stop;
    speed = Length2(walk);
    if (!(unsigned char)IsZero(speed, 0.00001f)) {
        float scale = share * stop / speed + 1.0f;

        walk->x *= scale;
        walk->y *= scale;
    }
}

void GCP_CollideBody__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    Moby *targets[32];
    VEC3 center;
    const VEC3 *position;
    int count = 0;
    float radius;
    int i;

    StartMove(&self->link);
    position = POS(self->moby);
    Copy3(&self->lastPosition, position);
    radius = self->height * 3.3f;
    if (G_levelId[0] != 0x1B) {
        const WorldGridIntersectResult **links;
        const WorldGridIntersectResult **link;
        const WorldGridIntersectResult **end;
        int resultCount;

        Add3(&center, position, &self->offset);
        links = CollectLinksInSphere(&center, radius, -1, 0x701);
        resultCount = links - g_dynaGridResults;
        link = g_dynaGridResults;
        end = link + resultCount;
        if (link != end) {
            do {
                if (IsBreakable(*link)) {
                    Moby *moby = (Moby *)(*link)->owner;
                    const BodyForm *form = &BODY(moby)->forms[moby->form];

                    if (COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(&center, radius, form->mesh, &moby->matrix)) {
                        targets[count] = moby;
                        count++;
                        if (count >= 32)
                            break;
                    }
                }
                link++;
            } while (link != end);
        }
        for (i = 0; i < count; i++)
            BODY(targets[i])->hit(targets[i], 2, 1.0f, 1, 0, 0, self->moby);
    }
    {
        VEC3 contact;
        VEC3 unused;
        VEC3 push;
        VEC3 delta;
        VEC3 pos;
        CollSurfaceInfo surface;
        VEC3 step;
        VEC3 normal;
        float distance;
        float reach;
        float ahead;
        float slide;
        int pass;

        reach = self->height * 3.0f;
        ahead = self->height * 3.8f;
        slide = self->dashing ? 0.0f : 0.5f;
        ScaleBy(&step, &self->offset, 0.5f);
        for (pass = 0; pass < 2; pass++) {
            MoveBy(POS(self->moby), &step);
            AddScaled(&pos, POS(self->moby), &self->up, ahead);
            if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
                    &center, &contact, &push, &delta, &distance, &surface, &pos, reach, 0x68, 0, 0, 0, 1)) {
                SubScaled(&push, &self->up, Dot3(&self->up, &push));
                MoveBy(POS(self->moby), &push);
                if ((unsigned char)Normalize(&normal, &push)) {
                    SlideWalk(&self->walk, &normal, slide);
                    self->walkSpeed = 0.0f;
                }
            }
        }
    }
    EndMove(&self->link);
}
