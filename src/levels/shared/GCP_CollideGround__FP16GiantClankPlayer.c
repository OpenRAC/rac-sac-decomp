/* GCP_CollideGround__FP16GiantClankPlayer -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the giant Clank player on the ground: a hit moves him along his up
 * vector and removes the downward velocity, a miss restores the last position.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;    /* 0x00 */
    float field_0C; /* 0x0C */
    void *moby;     /* 0x10 */
    int type;       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
    char pad_264[0xAC0 - 0x264];
    VEC3 up; /* 0xAC0 */
    char pad_ACC[0xAE8 - 0xACC];
    float height; /* 0xAE8 */
    char pad_AEC[0xB8C - 0xAEC];
    VEC3 velocity; /* 0xB8C */
    VEC3 position; /* 0xB98 */
    char pad_BA4[0xBAC - 0xBA4];
    float groundDistance; /* 0xBAC */
    VEC3 lastPosition;    /* 0xBB0 */
} GiantClankPlayer;

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *origin, float length, int flags, int arg5);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags,
    int arg6, int arg7, unsigned int arg8);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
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

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

void GCP_CollideGround__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    VEC3 start;
    CollSurfaceInfo info;
    VEC3 dir;
    float distance;
    float offset = self->height * 3.0f;
    VEC3 *pos = &self->moby->pos;
    float length = offset + self->height * 10.0f;
    int hit;

    if (self->up.y > 0.99f) {
        Set(&start, pos->x, pos->y + offset, pos->z);
        hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info,
            &start, length, 0x78, 0);
    } else {
        AddScaled(&start, pos, &self->up, offset);
        Negate(&dir, &self->up);
        hit = MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info,
            &start, &dir, length, 0x78, 0, 0, 0);
    }

    if (hit) {
        self->groundDistance = distance - offset;
        Scale(&dir, &self->up, -self->groundDistance);
        Add(&self->position, &dir);
        Add(&self->moby->pos, &dir);
        SubScaled(&self->velocity, &self->up, Min(Dot(&self->up, &self->velocity), 0.0f));
        self->groundDistance = 0.0f;
    } else {
        Copy(&self->moby->pos, &self->lastPosition);
    }
}
