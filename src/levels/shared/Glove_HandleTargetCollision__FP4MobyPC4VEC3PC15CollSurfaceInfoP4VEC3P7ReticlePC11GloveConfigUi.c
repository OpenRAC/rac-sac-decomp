/* Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decides whether the surface under the aiming point accepts the thrown
 * gadget, stores the point when it does, and draws the reticle on the surface.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned short flags;           /* 0x0C */
    char pad_0E[2];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct GloveConfig {
    char pad_00[0x18];
    float minNormalY;               /* 0x18 */
    char pad_1C[8];
    unsigned char anySurface;       /* 0x24 */
    unsigned char allowFlag4;       /* 0x25 */
} GloveConfig;

typedef struct Reticle Reticle;

extern const float g_reticle_defaultNormalOffset;

extern float sqrtf(float x);
extern void Reticle_SetInvalid__FP7Reticleb(Reticle *self, int invalid);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *self, const VEC3 *pos,
    const VEC3 *normal, float offset, unsigned int flags);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ unsigned char IsSolid(const CollSurfaceInfo *info)
{
    return !(unsigned char)(info->flags & 1);
}

static __inline__ int AcceptPoint(VEC3 *out, const VEC3 *point, const CollSurfaceInfo *info,
    const GloveConfig *config)
{
    if (info->flags & 4 ? config->allowFlag4
        : (config->anySurface || (config->minNormalY <= info->normal.y && IsSolid(info)))) {
        CopyVec3(out, point);
        return 1;
    }
    return 0;
}

static __inline__ void Normalized(VEC3 *out, const VEC3 *v)
{
    float length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    float inv = 1.0f / length;

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

int Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi(
    Moby *self, const VEC3 *point, const CollSurfaceInfo *info, VEC3 *out, Reticle *reticle,
    const GloveConfig *config, unsigned int ignoredId)
{
    VEC3 pos;
    VEC3 normal;
    int valid = 0;

    if (ignoredId == 0 || info->type != 2 || info->moby->type->id != ignoredId)
        valid = AcceptPoint(out, point, info, config);
    SetVec3(&pos, point->x + info->normal.x * 0.01f, point->y + info->normal.y * 0.01f,
        point->z + info->normal.z * 0.01f);
    Reticle_SetInvalid__FP7Reticleb(reticle, !valid);
    Normalized(&normal, &info->normal);
    Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(reticle, &pos, &normal,
        g_reticle_defaultNormalOffset, 0);
    return valid;
}
