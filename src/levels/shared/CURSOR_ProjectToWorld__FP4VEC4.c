/* CURSOR_ProjectToWorld__FP4VEC4 -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point of the world under the cursor by casting a ray from the camera,
 * keeps it for the rest of the frame and returns whether there is one.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Cursor {
    VEC2 screenPos;                 /* 0x00 */
    VEC4 worldPos;                  /* 0x08 */
    float speed;                    /* 0x18 */
    float acceleration;             /* 0x1C */
    unsigned int icon;              /* 0x20 */
    float unk_24;                   /* 0x24 */
    float scaleX;                   /* 0x28 */
    float scaleY;                   /* 0x2C */
    unsigned int color;             /* 0x30 */
    unsigned int context;           /* 0x34 */
    unsigned char enabled;          /* 0x38 */
    unsigned char staticCamera;     /* 0x39 */
} Cursor;

extern Cursor D_L01_0031C590;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern VEC4 G_ZeroVector;
extern float sqrtf(float x);
extern const MATRIX4 *DISPLAY_GetProjectionMatrix__Fv(void);
extern const MATRIX4 *DISPLAY_GetViewMatrix__Fv(void);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *m);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7,
    int arg8, unsigned int arg9);

typedef struct Result {
    unsigned char value;
} Result;

static __inline__ Result NearlyEqual(float a, float b, float epsilon)
{
    Result result;

    result.value = __builtin_fabsf(a - b) <= epsilon;
    return result;
}

static __inline__ Result VectorsEqual(const VEC4 *a, const VEC4 *b)
{
    Result equal;

    equal.value = 0;

    if (NearlyEqual(a->x, b->x, 0.00001f).value && NearlyEqual(a->y, b->y, 0.00001f).value
        && NearlyEqual(a->z, b->z, 0.00001f).value) {
        equal.value = 1;
    }
    return equal;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = a->x + b->x * scale;
    float y = a->y + b->y * scale;
    float z = a->z + b->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

int CURSOR_ProjectToWorld__FP4VEC4(VEC4 *world)
{
    const MATRIX4 *projection = DISPLAY_GetProjectionMatrix__Fv();
    const MATRIX4 *view = DISPLAY_GetViewMatrix__Fv();
    MATRIX4 camera;
    VEC3 local;
    VEC3 origin;
    VEC3 direction;
    CollSurfaceInfo info;
    float distance;

    if (!D_L01_0031C590.enabled)
        return 0;
    if (!VectorsEqual(&D_L01_0031C590.worldPos, &G_ZeroVector).value) {
        Copy((VEC3 *)world, (const VEC3 *)&D_L01_0031C590.worldPos);
        return 1;
    }
    if (!VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&camera, view))
        return 0;
    local.x = (D_L01_0031C590.screenPos.x * 2.0f - 1.0f) / projection->row[0].x;
    local.y = (-D_L01_0031C590.screenPos.y * 2.0f + 1.0f) / projection->row[1].y;
    local.z = -1.0f;
    Normalize(&local);
    Copy(&origin, (const VEC3 *)&camera.row[3]);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&direction, &camera, &local);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &origin,
            &direction, 10000.0f, 0x28, 0, 0, 0)) {
        AddScaled((VEC3 *)&D_L01_0031C590.worldPos, &origin, &direction, distance);
        Copy((VEC3 *)world, (const VEC3 *)&D_L01_0031C590.worldPos);
        return 1;
    }
    return 0;
}
