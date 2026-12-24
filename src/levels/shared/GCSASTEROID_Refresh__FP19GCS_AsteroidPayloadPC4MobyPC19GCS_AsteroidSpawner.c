/* GCSASTEROID_Refresh__FP19GCS_AsteroidPayloadPC4MobyPC19GCS_AsteroidSpawner -- 788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the spawner's placement into the payload, finds the first and last
 * curve points from which the asteroid is within the camera's far distance,
 * and links the payload into the list of the first one.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F9EA8.c.
 */

typedef struct GCS_AsteroidPayload GCS_AsteroidPayload;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCS_CurvePoint {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0x28];
    GCS_AsteroidPayload *asteroids; /* 0x34 */
} GCS_CurvePoint;

typedef struct GCS_Curve {
    GCS_CurvePoint *points; /* 0x00 */
    int count;              /* 0x04 */
} GCS_Curve;

typedef struct AsteroidForm {
    char pad_00[0x20];
    int file[10]; /* 0x20 */
} AsteroidForm;

typedef struct BoundingSphere {
    VEC3 center;
    float radius; /* 0x0C */
} BoundingSphere;

typedef struct GCS_AsteroidSpawner {
    float matrix[4][4]; /* 0x00 */
    float scale;        /* 0x40 */
    float unk_44[3];
} GCS_AsteroidSpawner;

struct GCS_AsteroidPayload {
    GCS_AsteroidPayload *next;   /* 0x00 */
    char pad_04[0x08];
    GCS_AsteroidSpawner spawner; /* 0x0C */
    AsteroidForm *form;          /* 0x5C */
    int first;                   /* 0x60 */
    int last;                    /* 0x64 */
    float time;                  /* 0x68 */
};

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;           /* 0x30 */
    char pad_3C[0x08];
    unsigned char form; /* 0x44 */
} Moby;

typedef struct GCS_CurveInterpolator {
    int index;
    float time;
} GCS_CurveInterpolator;

typedef struct GCS_World {
    int unk_00;
    GCS_Curve curve;     /* 0x00004 */
    char pad_0C[0x4408C];
    AsteroidForm *forms; /* 0x44098 */
} GCS_World;

extern GCS_World g_gcs;

extern float sqrtf(float x);
extern float GCSWORLD_GetCameraFarDistance__Fv(void);
extern void GCSUTIL_ResetCurveInterpolator__FP21GCS_CurveInterpolatori(GCS_CurveInterpolator *interpolator, int index);
extern void GCSUTIL_FindNearestPoint__FP21GCS_CurveInterpolatorPC9GCS_CurvePC4VEC3(GCS_CurveInterpolator *interpolator, GCS_Curve *curve, VEC3 *pos);
extern BoundingSphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(void *file, void *geom);
extern float GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(GCS_Curve *curve, GCS_CurveInterpolator *interpolator);

static __inline__ void Subtract(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Distance(VEC3 *a, VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

void GCSASTEROID_Refresh__FP19GCS_AsteroidPayloadPC4MobyPC19GCS_AsteroidSpawner(GCS_AsteroidPayload *payload, Moby *moby, GCS_AsteroidSpawner *spawner)
{
    GCS_Curve *curve = &g_gcs.curve;
    GCS_CurvePoint *points = curve->points;
    int count = curve->count;
    float far_distance = GCSWORLD_GetCameraFarDistance__Fv();
    float far_squared = far_distance * far_distance;
    GCS_CurveInterpolator nearest;
    VEC3 *pos;
    AsteroidForm *form;
    float radius;
    GCS_CurvePoint *low;
    GCS_CurvePoint *high;
    GCS_CurvePoint *end;
    int first;

    payload->spawner = *spawner;
    pos = &moby->pos;
    GCSUTIL_ResetCurveInterpolator__FP21GCS_CurveInterpolatori(&nearest, -1);
    GCSUTIL_FindNearestPoint__FP21GCS_CurveInterpolatorPC9GCS_CurvePC4VEC3(&nearest, curve, pos);
    form = &g_gcs.forms[moby->form];
    radius = spawner->scale * LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(form->file, 0)->radius;
    low = &points[nearest.index];
    if (low != points) {
        do {
            if (Distance(&low->pos, pos) - radius >= far_distance) {
                break;
            }
            low--;
        } while (low != points);
    }
    first = low - points;
    high = &points[nearest.index + 1];
    end = &points[count];
    for (; high != end; high++) {
        VEC3 offset;

        Subtract(&offset, pos, &high->pos);
        if (LengthSquared(&offset) >= far_squared) {
            break;
        }
    }
    payload->form = form;
    payload->first = first;
    payload->last = high - points;
    payload->time = GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(curve, &nearest);
    payload->next = low->asteroids;
    low->asteroids = payload;
}
