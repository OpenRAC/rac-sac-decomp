/* AcidFountain_Update__FP4Mobyf -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the camera is in range, fades the colour of the fountain between its idle and its
 * active colour according to the mode, and passes the colour's alpha to the drawn object.
 * The volume around the fountain is filled in but never read: the retail code
 * makes the same stores and the same call for the radius.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct FountainConfig {
    char pad_00[0xC];
    float rangeSquared;                     /* 0x0C */
    unsigned int idleColor;                 /* 0x10 */
    char pad_14[0x1C];
    float fadeStep;                         /* 0x30 */
    unsigned int activeColor;               /* 0x34 */
} FountainConfig;

typedef struct FountainState {
    char pad_00[0x28];
    FountainConfig *config;                 /* 0x28 */
} FountainState;

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long bits_00 : 41;        /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long bits_49 : 15;
} ApeObj;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[6];
    ApeObj *object;                         /* 0x4C */
    char pad_50[8];
    FountainState *state;                   /* 0x58 */
    char pad_5C[0xC];
    unsigned int baseColor;                 /* 0x68 */
    unsigned int color;                     /* 0x6C */
    float fade;                             /* 0x70 */
} Moby;

typedef struct MATRIX4 {
    float rows[3][4];                       /* 0x00 */
    VEC3 pos;                               /* 0x30 */
    float pos_w;                            /* 0x3C */
} MATRIX4;

/* The volume around the fountain. */
typedef struct FountainVolume {
    VEC3 pos;                               /* 0x00 */
    int field_0C;                           /* 0x0C */
    float radius;                           /* 0x10 */
    float field_14;                         /* 0x14 */
    float field_18;                         /* 0x18 */
} FountainVolume;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern VEC3 g_zeroVec3;
extern float MOBY_GetMeshRadius__FPC4Moby(const Moby *moby);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void AcidFountain_Update__FP4Mobyf(Moby *self, float dt)
{
    FountainState *state = self->state;
    const MATRIX4 *camera = CameraMatrix();
    VEC3 offset;
    FountainVolume volume;

    if (camera != 0) {
        Sub(&offset, &self->pos, &camera->pos);
    } else {
        Sub(&offset, &self->pos, &g_zeroVec3);
    }
    if (LengthSquared(&offset) >= state->config->rangeSquared) {
        return;
    }
    Copy(&volume.pos, &self->pos);
    volume.pos.y += 0.53f;
    volume.radius = MOBY_GetMeshRadius__FPC4Moby(self) * 0.85f;
    volume.field_18 = 0.2f;
    volume.field_14 = 0.1f;
    volume.field_0C = 0;
    switch (self->mode) {
    case 1:
        self->baseColor = state->config->idleColor;
        break;
    case 2:
        self->baseColor = COLOR_Lerp__FUiUif(state->config->idleColor, state->config->activeColor, self->fade);
        self->fade += state->config->fadeStep;
        if (self->fade > 1.0f) {
            self->mode = 3;
        }
        break;
    case 3:
        self->baseColor = state->config->activeColor;
        break;
    default:
        self->mode = 1;
        self->baseColor = state->config->idleColor;
        self->fade = 0.0f;
        break;
    }
    self->color = self->baseColor;
    if (self->object != 0) {
        self->object->alpha = self->color >> 24;
    }
}
