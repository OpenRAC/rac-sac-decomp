/* func_L01_12D340 -- 984 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spawns one of the two crossed streaks of the flash of a teleporter, in the middle of its
 * owner and along an axis of the camera, and chooses its update callback: a streak that
 * travels comes from its origin, the other one grows at once and drifts away. The retail
 * code tests twice in a row whether the camera was updated; both tests are kept.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    VEC3 axisX;
    float pad_0C;
    VEC3 axisY;                     /* 0x10 */
    float pad_1C;
    VEC3 axisZ;                     /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct FlashConfig {
    unsigned int color;             /* 0x00 */
    float growTime;                 /* 0x04 */
    float fadeTime;                 /* 0x08 */
    float length;                   /* 0x0C */
    float width;                    /* 0x10 */
    float towardCamera;             /* 0x14 */
    float height;                   /* 0x18 */
} FlashConfig;

typedef struct FlashData {
    const MATRIX4 *owner;           /* 0x00 */
    const FlashConfig *config;      /* 0x04 */
    VEC3 pos;                       /* 0x08 */
    VEC3 velocity;                  /* 0x14 */
    VEC3 origin;                    /* 0x20 */
    float rate;                     /* 0x2C */
    float progress;                 /* 0x30 */
    float time;                     /* 0x34 */
    unsigned char stage;            /* 0x38 */
    unsigned char horizontal;       /* 0x39 */
    unsigned char travels;          /* 0x3A */
} FlashData;

typedef struct FlashEnd {
    unsigned int color;             /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    float width;                    /* 0x10 */
} FlashEnd;

typedef struct Flash {
    void (*update)(struct Flash *flash);
    char pad_04[4];
    FlashEnd start;                 /* 0x08 */
    FlashEnd end;                   /* 0x1C */
    FlashData data;                 /* 0x30 */
} Flash;

extern unsigned short D_L01_0032570C;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;

extern Flash *PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int layer, int blend, unsigned short texture, int access, int resolution);

void func_L01_12D718(Flash *flash);
void func_L01_12DA40(Flash *flash);

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

void func_L01_12D340(const MATRIX4 *owner, const FlashConfig *config, int horizontal, int travels,
    const VEC3 *velocity, const VEC3 *origin)
{
    Flash *flash = PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
        0, 3, D_L01_0032570C, 0, 1);

    if (flash != 0) {
        FlashData *data = &flash->data;
        const MATRIX4 *camera;
        VEC3 tmp;

        flash->end.color = flash->start.color = config->color;
        data->horizontal = horizontal;
        data->config = config;
        data->owner = owner;
        data->progress = 0.0f;
        data->time = 0.0f;
        data->travels = travels;
        Copy(&data->velocity, velocity);
        camera = CameraMatrix() ? CameraMatrix() : &g_identityMatrix;
        Scale(&tmp, &camera->axisZ, -config->towardCamera);
        Add(&data->pos, &data->owner->pos, &tmp);
        AddScaled(&data->pos, &data->pos, &data->owner->axisY, config->height);
        if (horizontal) {
            Copy(&tmp, &camera->axisX);
        } else {
            Copy(&tmp, &camera->axisY);
        }
        if (travels) {
            Copy(&data->origin, origin);
            data->stage = 0;
            flash->update = func_L01_12DA40;
            data->rate = (1.0f / 25.0f) / config->growTime;
            flash->end.width = flash->start.width = config->width * 0.5f;
            AddScaled(&flash->start.pos, &data->pos, &tmp, config->length * 0.5f);
            AddScaled(&flash->end.pos, &data->pos, &tmp, -config->length * 0.5f);
        } else {
            data->stage = 1;
            flash->update = func_L01_12D718;
            data->rate = (1.0f / 25.0f) / config->fadeTime;
            flash->end.width = flash->start.width = 0.01f;
            AddScaled(&flash->start.pos, &data->pos, &tmp, 0.1f);
            AddScaled(&flash->end.pos, &data->pos, &tmp, -0.1f);
        }
    }
}
