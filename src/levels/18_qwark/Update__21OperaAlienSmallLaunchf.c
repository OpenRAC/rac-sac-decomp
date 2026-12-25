/* Update__21OperaAlienSmallLaunchf -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a launched alien along its falling path. It bounces off the world and off the
 * player with a part of its speed, and never sinks below height zero.
 * The contact, push, delta and distance that the world test reports are not used.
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

typedef struct MobyCollPrim MobyCollPrim;
typedef struct CollisionMesh CollisionMesh;

typedef struct MobyCollPrims {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    const MobyCollPrims *prims;     /* 0x10 */
    const CollisionMesh *mesh;      /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Navigate Navigate;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    Navigate *navigate;             /* 0x54 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

typedef struct LaunchData {
    VEC3 velocity;                  /* 0x00 */
    float gravity;                  /* 0x0C */
} LaunchData;

typedef struct StateMachine {
    char pad_00[0xC];
    LaunchData *data;               /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, VEC3 *contact, VEC3 *push, VEC3 *delta, float *distance, CollSurfaceInfo *surface,
    const VEC3 *pos, float radius, int a, int b, int c, unsigned int mask, int flag);
extern void VEC_ReflectAndInvert__FP4VEC3PC4VEC3T1(VEC3 *out, const VEC3 *in, const VEC3 *normal);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *navigate, VEC4 *position);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *pos, float radius, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *pos, float radius, const CollisionMesh *mesh, const MATRIX4 *matrix);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void ClampMin(float *value, float min)
{
    if (*value < min)
        *value = min;
}

/* Makes a vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    float scale;

    scale = 1.0f / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return length;
}

static __inline__ unsigned char TestSphereWithMoby(const VEC3 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];

    if (form->prims != 0)
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
            pos, radius, form->prims->prims, form->prims->count, &moby->matrix);
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, radius, form->mesh,
                                                                        &moby->matrix);
}

void Update__21OperaAlienSmallLaunchf(State *self, float dt)
{
    LaunchData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    VEC3 point;
    CollSurfaceInfo surface;
    VEC3 contact;
    VEC3 push;
    VEC3 delta;
    VEC3 direction;
    float distance;

    data->velocity.y += data->gravity;
    Add((VEC3 *)&moby->matrix.row[3], (VEC3 *)&moby->matrix.row[3], &data->velocity);
    Copy(&point, (VEC3 *)&moby->matrix.row[3]);
    point.y += 1.0f;
    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
            &point, &contact, &push, &delta, &distance, &surface, &point, 1.0f, 0x828, 0, 0, 0, 1)) {
        float speed;

        Copy((VEC3 *)&moby->matrix.row[3], &point);
        moby->matrix.row[3].y -= 1.0f;
        speed = Normalize(&direction, &data->velocity);
        VEC_ReflectAndInvert__FP4VEC3PC4VEC3T1(&data->velocity, &direction, &surface.normal);
        Scale(&data->velocity, &data->velocity, speed * 0.3f);
    }
    if (TestSphereWithMoby((VEC3 *)&moby->matrix.row[3], 1.0f, g_pActivePlayer->moby)) {
        Scale(&data->velocity, &data->velocity, -0.3f);
        data->gravity *= 1.0f / 0.3f;
    }
    ClampMin(&moby->matrix.row[3].y, 0.0f);
    Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(navigate, &moby->matrix.row[3]);
}
