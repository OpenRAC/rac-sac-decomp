/* Arena4CameraBottom_Init__FP4Moby -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the camera's content, gives it a random start value, converts its two
 * angle limits from degrees to radians and hands its inverted visibility mask to the drawn
 * object. The test of the inverted mask always succeeds, as in the retail code.
 */

typedef struct CameraContent {
    int unk_00;                     /* 0x00 */
    const void *vtbl;               /* 0x04 */
    struct Moby *cameraTop;         /* 0x08 */
    void *flashlight;               /* 0x0C */
    char pad_10[0xC];
    float angle;                    /* 0x1C */
    unsigned char unk_20;           /* 0x20 */
    unsigned char reversed;         /* 0x21 */
    char pad_22[6];
    float phase;                    /* 0x28 */
} CameraContent;

typedef struct CameraParams {
    int unk_00;                     /* 0x00 */
    float idleLimit;                /* 0x04 */
    float activeLimit;              /* 0x08 */
} CameraParams;

typedef struct ApeObj {
    char pad_00[0x118];
    unsigned int hiddenGroups;      /* 0x118 */
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short groupMask;       /* 0x74 */
    char pad_76[2];
    unsigned int unk_78 : 16;       /* 0x78 */
    unsigned int unk_7A : 4;        /* 0x7A */
    unsigned int unk_7A_4 : 12;
} Moby;

extern const char _vt$12EnemyContent[];
extern int rand(void);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);

static __inline__ void ConstructContent(CameraContent *self)
{
    if (self != 0)
        self->vtbl = _vt$12EnemyContent;
}

static __inline__ float ToRadians(float degrees)
{
    return degrees * 3.14159274f / 180.0f;
}

static __inline__ void SetHiddenGroups(ApeObj *object, unsigned int groups)
{
    object->hiddenGroups = groups;
}

int Arena4CameraBottom_Init__FP4Moby(Moby *self)
{
    CameraContent *content = self->state;
    CameraParams *params = self->params;
    unsigned int hidden;

    ConstructContent(content);
    self->flags |= 0x10;
    content->unk_20 = 0;
    content->reversed = 0;
    content->flashlight = 0;
    content->angle = 0.0f;
    content->phase = rand() * 4.65661287e-10f;
    params->idleLimit = ToRadians(params->idleLimit);
    params->activeLimit = ToRadians(params->activeLimit);
    self->flags |= 0x20;
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->groupMask, 1, 0);
    self->unk_7A = 2;
    hidden = ~self->groupMask;
    if (hidden != 0)
        SetHiddenGroups(self->object, hidden);
    return 1;
}
