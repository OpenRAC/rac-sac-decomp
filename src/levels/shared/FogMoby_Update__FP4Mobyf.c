/* FogMoby_Update__FP4Mobyf -- 1344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the camera is inside the trigger of the fog volume, sets the global fog, blended
 * from one end of a box to the other, and replaces the sky with a card of the fog colour.
 * In a sphere or a cylinder the second end counts with a weight of zero, which is still
 * multiplied out. The alpha of the packed colour is always zero.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Trigger {
    char pad_00[0x4];
    MATRIX4 localToWorld; /* 0x04 */
    MATRIX4 worldToLocal; /* 0x44 */
    char pad_84[0x4];
    unsigned char shape; /* 0x88 */
} Trigger;

typedef struct FogEnd {
    float nearDistance;     /* 0x00 */
    float farDistance;      /* 0x04 */
    unsigned char color[4]; /* 0x08 */
} FogEnd;

typedef struct FogParams {
    Trigger *trigger;      /* 0x00 */
    FogEnd ends[2];        /* 0x04 */
    unsigned char hideSky; /* 0x1C */
} FogParams;

typedef struct Moby {
    char pad_00[0x54];
    FogParams *params; /* 0x54 */
} Moby;

typedef struct DrawObj DrawObj;

extern unsigned char g_cam_HasBeenUpdated;
extern const MATRIX4 g_cam_worldMat;
extern const VEC3 G_ZeroVector;
extern unsigned int D_L01_003ACE40;
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern void LEVEL_SetSkyVisibility__FUiUi(unsigned int set, unsigned int clear);
extern DrawObj *DRAW_DrawCard2DUntexturedImmediate__FiiUiUiUsUiUi(int x, int y, unsigned int width, unsigned int height, unsigned short depth, unsigned int color, unsigned int material);
extern void FOG_SetProperties__FffUif(float nearDistance, float farDistance, unsigned int color, float density);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    const MATRIX4 *camera;

    if (g_cam_HasBeenUpdated) {
        camera = &g_cam_worldMat;
    } else {
        camera = 0;
    }
    return camera;
}

static __inline__ const VEC3 *GetCameraPos(void)
{
    const MATRIX4 *camera = GetCameraMatrix();

    return camera != 0 ? (const VEC3 *)&camera->pos : &G_ZeroVector;
}

#define LENGTH(v) sqrtf((v).x * (v).x + (v).y * (v).y + (v).z * (v).z)

static __inline__ int IsInCube(const VEC3 *p)
{
    return -1.0f <= p->x && p->x <= 1.0f && -1.0f <= p->y && p->y <= 1.0f && -1.0f <= p->z && p->z <= 1.0f;
}

static __inline__ int IsInSphere(const VEC3 *p)
{
    return p->x * p->x + p->y * p->y + p->z * p->z <= 1.0f;
}

static __inline__ int IsInCylinder(const VEC3 *p)
{
    return -1.0f <= p->y && p->y <= 1.0f && p->x * p->x + p->z * p->z <= 1.0f;
}

static __inline__ unsigned int PackColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

/* Mixes the two ends of the fog. */
#define BLEND_ENDS(a, b) \
    { \
        nearDistance = params->ends[0].nearDistance * (a) + params->ends[1].nearDistance * (b); \
        farDistance = params->ends[0].farDistance * (a) + params->ends[1].farDistance * (b); \
        red = (unsigned char)(params->ends[0].color[0] * (a) + params->ends[1].color[0] * (b)); \
        green = (unsigned char)(params->ends[0].color[1] * (a) + params->ends[1].color[1] * (b)); \
        blue = (unsigned char)(params->ends[0].color[2] * (a) + params->ends[1].color[2] * (b)); \
    }

void FogMoby_Update__FP4Mobyf(Moby *self, float dt)
{
    FogParams *params = self->params;
    Trigger *trigger = params->trigger;
    unsigned char alpha = 0;
    unsigned char red = 0;
    unsigned char green = 0;
    unsigned char blue = 0;
    float nearDistance = 0.0f;
    float farDistance = 10.0f;
    float density = 0.0f;
    int inside;
    unsigned int color;
    VEC3 local;
    const VEC3 *point = GetCameraPos();

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&local, &trigger->worldToLocal, point);
    switch (trigger->shape) {
    case 0:
        inside = IsInCube(&local);
        if (inside) {
            float t = (local.x + 1.0f) * 0.5f;
            float s = 1.0f - t;
            float width = LENGTH(trigger->localToWorld.right);
            float length = LENGTH(trigger->localToWorld.forward);
            float height = LENGTH(trigger->localToWorld.up);

            density = width * length * height;
            BLEND_ENDS(t, s)
        }
        break;
    case 1:
        inside = IsInSphere(&local);
        if (inside) {
            BLEND_ENDS(1.0f, 0.0f)
        }
        break;
    case 2:
        inside = IsInCylinder(&local);
        if (inside) {
            BLEND_ENDS(1.0f, 0.0f)
        }
        break;
    default:
        inside = 0;
        break;
    }
    color = PackColor(red, green, blue, alpha);
    if (inside) {
        if (params->hideSky) {
            LEVEL_SetSkyVisibility__FUiUi(0, 0xFFFFFFFF);
            DRAW_DrawCard2DUntexturedImmediate__FiiUiUiUsUiUi(0, 0, 480, 272, 0xFFFF, color, D_L01_003ACE40);
        }
        FOG_SetProperties__FffUif(nearDistance, farDistance, color, density);
    } else if (params->hideSky) {
        LEVEL_SetSkyVisibility__FUiUi(0xFFFFFFFF, 0xFFFFFFFF);
    }
}
