/* MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a glow particle at a fixed offset in the space of the object it is
 * attached to, then pulls it towards the camera by half its size.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float m[4][4]; } MATRIX4;

typedef struct Particle {
    char pad_00[0xC];
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
} Particle;

typedef struct MobyOffsetGlow_Data {
    VEC3 offset;                            /* 0x00 */
    const float *matrix;                    /* 0x0C */
} MobyOffsetGlow_Data;

extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);

static __inline__ const float *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return g_cam_worldMat[0];
    }
    return 0;
}

static __inline__ void Scale(VEC3 *out, const float *v, float k)
{
    out->x = k * v[0];
    out->y = k * v[1];
    out->z = k * v[2];
}

static __inline__ void Add(VEC3 *out, const float *a, const VEC3 *b)
{
    out->x = a[0] + b->x;
    out->y = a[1] + b->y;
    out->z = a[2] + b->z;
}

static __inline__ void Accumulate(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Sub(VEC3 *out, const float *a, const VEC3 *b)
{
    out->x = a[0] - b->x;
    out->y = a[1] - b->y;
    out->z = a[2] - b->z;
}

/* Gives a vector a new length, or copies it when it is almost zero. */
static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-07f) {
        *out = *v;
    } else {
        float scale = length / sqrtf(square);

        out->x = v->x * scale;
        out->y = v->y * scale;
        out->z = v->z * scale;
    }
}

static __inline__ void TransformPoint(VEC3 *out, const float *m, const VEC3 *p)
{
    VEC3 part;
    float x = p->x;
    float y = p->y;
    float z = p->z;

    Scale(&part, m, x);
    Add(out, m + 12, &part);
    Scale(&part, m + 4, y);
    Accumulate(out, &part);
    Scale(&part, m + 8, z);
    Accumulate(out, &part);
}

void MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data(Particle *self, MobyOffsetGlow_Data *data)
{
    VEC3 pos;
    const float *camera;

    TransformPoint(&pos, data->matrix, &data->offset);
    if (CameraMatrix() != 0) {
        camera = CameraMatrix();
    } else {
        camera = g_identityMatrix.m[0];
    }
    {
        VEC3 toCamera;

        Sub(&toCamera, camera + 12, &pos);
        SetLength(&toCamera, &toCamera, self->size * 0.5f);
        Accumulate(&pos, &toCamera);
    }
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
}
