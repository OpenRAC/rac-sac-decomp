/* Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray along the first person aim, limited to the highest throwing angle
 * of the glove, and puts the reticle where the ray meets the world.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4]; /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

typedef struct GloveConfig {
    char pad_00[0x1C];
    float maxForward; /* 0x1C */
    float maxUp;      /* 0x20 */
} GloveConfig;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

struct Reticle;

extern PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);
extern int Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi(
    Moby *moby, const VEC3 *point, const CollSurfaceInfo *surface, VEC3 *target,
    struct Reticle *reticle, const GloveConfig *config, unsigned int color);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CrossVector(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float DotVector(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void ScaleVector(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void AddScaledVector(VEC3 *out, const VEC3 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

int Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(
    Moby *moby, const MATRIX4 *aim, VEC3 *target, struct Reticle *reticle,
    const GloveConfig *config, unsigned int color)
{
    VEC3 level;
    VEC3 raised;
    VEC3 origin;
    VEC3 dir;
    CollSurfaceInfo surface;
    VEC3 point;
    float distance;
    const VEC3 *right = (const VEC3 *)&aim->row[0];
    const VEC3 *up = (const VEC3 *)&MOBY_GetOwner__FPC4Moby(moby)->moby->matrix.row[1];
    float ahead;

    CrossVector(&level, right, up);
    ahead = DotVector((const VEC3 *)&aim->row[2], &level);
    CrossVector(&raised, (const VEC3 *)&aim->row[2], &level);
    CopyVector(&origin, (const VEC3 *)&aim->row[3]);
    if (DotVector(right, &raised) >= 0.0f || ahead > config->maxForward) {
        ScaleVector(&dir, &level, config->maxForward);
        AddScaledVector(&dir, up, config->maxUp);
    } else {
        CopyVector(&dir, (const VEC3 *)&aim->row[2]);
    }
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &surface, &origin, &dir, 15.0f, 0x78, 0, 0, 0)) {
        point.x = origin.x + dir.x * distance;
        point.y = origin.y + dir.y * distance;
        point.z = origin.z + dir.z * distance;
        return Glove_HandleTargetCollision__FP4MobyPC4VEC3PC15CollSurfaceInfoP4VEC3P7ReticlePC11GloveConfigUi(
            moby, &point, &surface, target, reticle, config, 0);
    } else {
        return 0;
    }
}
