/* Lvl07CameraBottom_Init__FP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the camera's content, gives it a random start value and converts its two
 * angle limits from degrees to radians. Fails when the camera has no controller.
 *
 * Adapted from rac-sac-decomp src/levels/21_shower/Arena4CameraBottom_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct AlertData {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    VEC2 pos;                       /* 0x08 */
    int unk_10;                     /* 0x10 */
} AlertData;

typedef struct CameraContent {
    int unk_00;                     /* 0x00 */
    const void *vtbl;               /* 0x04 */
    struct Moby *cameraTop;         /* 0x08 */
    void *flashlight;               /* 0x0C */
    char pad_10[0xC];
    float angle;                    /* 0x1C */
    unsigned char lit;              /* 0x20 */
    unsigned char unk_21;           /* 0x21 */
    unsigned char unk_22;           /* 0x22 */
    unsigned char unk_23;           /* 0x23 */
    float phase;                    /* 0x24 */
    AlertData alert;                /* 0x28 */
} CameraContent;

typedef struct CameraParams {
    struct Moby *controller;        /* 0x00 */
    float idleLimit;                /* 0x04 */
    float activeLimit;              /* 0x08 */
} CameraParams;

typedef struct Moby {
    char pad_00[0x54];
    CameraParams *params;           /* 0x54 */
    CameraContent *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short groupMask;       /* 0x74 */
    char pad_76[2];
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int kind : 4;          /* 0x7A */
    unsigned int unk_7A_4 : 12;
} Moby;

extern const char _vt$12EnemyContent[];
extern VEC3 g_zeroVec3;
extern int rand(void);

static __inline__ void ConstructContent(CameraContent *self)
{
    if (self != 0)
        self->vtbl = _vt$12EnemyContent;
}

static __inline__ float ToRadians(float degrees)
{
    return degrees * 3.14159274f / 180.0f;
}

static __inline__ void SetXZ(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ void InitAlert(AlertData *self, const VEC3 *pos)
{
    self->unk_10 = 0;
    SetXZ(&self->pos, pos);
    self->unk_00 = 0;
    self->unk_04 = 0;
}

int Lvl07CameraBottom_Init__FP4Moby(Moby *self)
{
    CameraContent *content = self->state;
    CameraParams *params = self->params;

    ConstructContent(content);
    self->flags |= 0x10;
    content->lit = 0;
    content->unk_21 = 0;
    content->unk_22 = 0;
    content->unk_23 = 0;
    content->flashlight = 0;
    content->angle = 0.0f;
    content->phase = rand() * 4.65661287e-10f;
    params->idleLimit = ToRadians(params->idleLimit);
    params->activeLimit = ToRadians(params->activeLimit);
    if (params->controller == 0)
        return 0;
    InitAlert(&content->alert, &g_zeroVec3);
    self->groupMask = 2;
    self->kind = 2;
    return 1;
}
