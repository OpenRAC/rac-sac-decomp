/* Begin__19ArenaEnterCafeteria -- 788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the enemy at the start of its entrance path, facing the second point,
 * and starts the entrance animation.
 * The height difference between the points is stored and then replaced by zero, as in the retail code.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct AnimData {
    unsigned int anim; /* 0x00 */
    float blend; /* 0x04 */
    float start; /* 0x08 */
} AnimData;

typedef struct Path {
    char pad_00[0x4];
    VEC4 *points; /* 0x04 */
} Path;

typedef struct SpawnerParams {
    Path *path; /* 0x00 */
} SpawnerParams;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x14];
    SpawnerParams *params; /* 0x54 */
} Moby;

typedef struct ArenaEnterData {
    VEC3 pos; /* 0x00 */
    int field_0C; /* 0x0C */
    int field_10; /* 0x10 */
    int field_14; /* 0x14 */
    int field_18; /* 0x18 */
    unsigned char field_1C; /* 0x1C */
    unsigned char field_1D; /* 0x1D */
    unsigned char field_1E; /* 0x1E */
    unsigned char field_1F; /* 0x1F */
} ArenaEnterData;

typedef struct BehaviorOwner {
    char pad_00[0xC];
    struct ArenaEnterData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} BehaviorOwner;

typedef struct ArenaEnterConfig {
    char pad_00[0x4];
    const AnimData *anim; /* 0x04 */
} ArenaEnterConfig;

typedef struct ArenaEnterCafeteria {
    char pad_00[0x4];
    BehaviorOwner *owner; /* 0x04 */
    char pad_08[0x8];
    const ArenaEnterConfig *config; /* 0x10 */
    char pad_14[0xC];
    Moby *spawner; /* 0x20 */
} ArenaEnterCafeteria;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(struct ArenaEnterCafeteria *self, const AnimData *anim, int restart, int loop, float time);
extern void Begin__10ArenaEnter(ArenaEnterCafeteria *self);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void NormalizeInPlace(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void SetPosition(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void InitData(ArenaEnterData *data)
{
    data->field_1D = 0;
    data->field_1C = 0;
    data->field_18 = 0;
    data->field_14 = 0;
    data->field_1F = 0;
    data->field_1E = 0;
    data->field_0C = 0;
    data->field_10 = 0;
}

void Begin__19ArenaEnterCafeteria(ArenaEnterCafeteria *self)
{
    ArenaEnterData *data = self->owner->data;
    Moby *moby = self->owner->moby;
    Path *path;

    InitData(data);
    path = self->spawner->params->path;
    Subtract(&moby->matrix.forward, &path->points[1], &path->points[0]);
    moby->matrix.forward.y = 0.0f;
    NormalizeInPlace(&moby->matrix.forward);
    Cross(&moby->matrix.right, &G_UpVector, &moby->matrix.forward);
    moby->matrix.right.w = 0.0f;
    Normalize(&moby->matrix.right);
    Cross(&moby->matrix.up, (const VEC3 *)&moby->matrix.forward, &moby->matrix.right);
    moby->matrix.up.w = 0.0f;
    SetPosition(&moby->matrix.pos, &path->points[0]);
    Copy3(&data->pos, &path->points[0]);
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->anim, 0, 1, 0.0f);
    Begin__10ArenaEnter(self);
}
