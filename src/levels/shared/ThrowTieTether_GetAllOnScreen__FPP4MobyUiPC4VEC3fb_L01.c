/* ThrowTieTether_GetAllOnScreen__FPP4MobyUiPC4VEC3fb -- 724 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the tethers that are on the screen and near enough, sorted by how close they are
 * to the middle of the view, and returns how many there are. As in the original, it tests
 * twice whether the camera has been updated, and once it has found a tether it fills max
 * entries of the list, even when fewer were found.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct TetherParams {
    void *anchors[3];               /* 0x00 */
    unsigned char highPriority;     /* 0x0C */
} TetherParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    TetherParams *params;           /* 0x54 */
    char pad_58[0x0C];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct CameraMatrix {
    VEC3 right;                     /* 0x00 */
    float unk_0C;
    VEC3 up;                        /* 0x10 */
    float unk_1C;
    VEC3 forward;                   /* 0x20 */
    float unk_2C;
    VEC3 pos;                       /* 0x30 */
    float unk_3C;
} CameraMatrix;

typedef struct TetherOnScreen {
    Moby *moby;                     /* 0x00 */
    float alignment;                /* 0x04 */
} TetherOnScreen;

typedef struct MobyPointer {
    Moby *moby;
} MobyPointer;

extern unsigned char g_cam_HasBeenUpdated;
extern CameraMatrix g_cam_worldMat;
extern MobyPointer g_pFirstTether;
extern MobyPointer g_pLastTether;

extern float sqrtf(float x);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern int ThrowTieTether_GetAllOnScreenComparison__FPCvT0(const void *a, const void *b);
extern void qsort(void *base, unsigned int count, unsigned int width,
                  int (*comparator)(const void *, const void *));

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = LengthSquared(v);

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ CameraMatrix *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

unsigned int ThrowTieTether_GetAllOnScreen__FPP4MobyUiPC4VEC3fb(Moby **out, unsigned int max,
                                                                const VEC3 *pos, float radiusSq,
                                                                int highPriorityOnly)
{
    TetherOnScreen found[32];
    const VEC3 *cameraPos = &GetCameraMatrix()->pos;
    const VEC3 *cameraDir = &GetCameraMatrix()->forward;
    unsigned int count = 0;
    Moby *moby;

    for (moby = g_pFirstTether.moby; moby < g_pLastTether.moby; moby++) {
        if ((moby->flags & 0x431) == 1 && (!highPriorityOnly || moby->params->highPriority) &&
            DistanceSquared(pos, &moby->pos) <= radiusSq && GU_IsOnScreen__FPC4VEC3(&moby->pos)) {
            VEC3 dir;

            found[count].moby = moby;
            Subtract(&dir, &moby->pos, cameraPos);
            Normalize(&dir);
            found[count].alignment = Dot(&dir, cameraDir);
            count++;
            if (count >= 32) {
                break;
            }
        }
    }
    if (count != 0) {
        unsigned int i;

        qsort(found, count, sizeof(found[0]), ThrowTieTether_GetAllOnScreenComparison__FPCvT0);
        for (i = 0; i < max; i++) {
            out[i] = found[i].moby;
        }
    }
    return count;
}
