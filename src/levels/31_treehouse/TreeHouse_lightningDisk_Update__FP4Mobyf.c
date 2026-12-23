/* TreeHouse_lightningDisk_Update__FP4Mobyf -- 968 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the disk through its eight frame cycle and, in the first four frames,
 * aims one lightning tree in a random direction around the disk and spawns it.
 */

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct {
    char pad_00[8];
    MATRIX4 matrix; /* 0x08 */
    char pad_48[0x30];
} LightningTreeConfig;

typedef struct {
    int unk_00;
    unsigned int frame; /* 0x04 */
} LightningDiskState;

typedef struct Moby {
    MATRIX4 matrix;            /* 0x00 */
    char pad_40[0x18];
    LightningDiskState *state; /* 0x58 */
} Moby;

extern LightningTreeConfig D_L31_0038A190[]; /* one tree for each of the first four frames */
extern const VEC3 D_L31_00286A58;            /* where the trees start, in the disk's space */
extern const VEC3 G_UpVector;

extern int rand(void);
extern float sqrtf(float x);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(Moby *moby, const LightningTreeConfig *config);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.6566128730773926e-10f);
}

static __inline__ void Normalize(VEC4 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ void NormalizeSafe(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    CopyVec4(&m->forward, forward);
    Cross((VEC3 *)&m->right, up, (VEC3 *)&m->forward);
    m->right.w = 0.0f;
    NormalizeSafe(&m->right);
    Cross((VEC3 *)&m->up, (VEC3 *)&m->forward, (VEC3 *)&m->right);
    m->up.w = 0.0f;
}

void TreeHouse_lightningDisk_Update__FP4Mobyf(Moby *self, float dt)
{
    LightningDiskState *state = self->state;

    state->frame = (state->frame + 1) & 7;
    if (state->frame < 4) {
        unsigned int i = state->frame;
        VEC4 dir;

        dir.w = 0.0f;
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f((VEC3 *)&dir, (VEC3 *)&self->matrix.right, (VEC3 *)&self->matrix.forward,
                                                    RandomRange(-3.1415927f, 3.1415927f));
        Normalize(&dir);
        BuildBasis(&D_L31_0038A190[i].matrix, &dir, &G_UpVector);
        CopyVec3((VEC3 *)&D_L31_0038A190[i].matrix.pos, (VEC3 *)&self->matrix.pos);
        AddScaled((VEC3 *)&D_L31_0038A190[i].matrix.pos, (VEC3 *)&self->matrix.forward, D_L31_00286A58.x);
        AddScaled((VEC3 *)&D_L31_0038A190[i].matrix.pos, (VEC3 *)&self->matrix.up, D_L31_00286A58.y);
        AddScaled((VEC3 *)&D_L31_0038A190[i].matrix.pos, (VEC3 *)&self->matrix.right, D_L31_00286A58.z);
        LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &D_L31_0038A190[i]);
    }
}
