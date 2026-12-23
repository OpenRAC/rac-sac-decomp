/* ThrowTie_IsTargetVisible__FP6PLAYERP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the target lies close enough to the middle of the camera's view.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PLAYER PLAYER;

typedef struct CameraMatrix {
    VEC3 right;   /* 0x00 */
    float unk_0C;
    VEC3 up;      /* 0x10 */
    float unk_1C;
    VEC3 forward; /* 0x20 */
    float unk_2C;
    VEC3 pos;     /* 0x30 */
    float unk_3C;
} CameraMatrix;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern CameraMatrix g_cam_worldMat;
extern float sqrtf(float x);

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

static __inline__ CameraMatrix *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

int ThrowTie_IsTargetVisible__FP6PLAYERP4Moby(PLAYER *player, Moby *target)
{
    CameraMatrix *camera = GetCameraMatrix();
    VEC3 dir;

    Subtract(&dir, &target->pos, &camera->pos);
    Normalize(&dir);
    return Dot(&camera->forward, &dir) >= 0.85f;
}
