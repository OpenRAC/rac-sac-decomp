/* SetupNewPrediction__14WindFireAttack -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the direction of the next shot: mostly close to straight ahead,
 * otherwise well to one side or the other.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby Moby;

typedef struct FireWall {
    Moby *moby;                             /* 0x00 */
    int time;                               /* 0x04 */
} FireWall;

typedef struct VortexData {
    char pad_000[0x2F4];
} VortexData;

typedef struct WindFireData {
    int shotDelay;                          /* 0x000 */
    int timer;                              /* 0x004 */
    VEC3 *startPos;                         /* 0x008 */
    unsigned char active;                   /* 0x00C */
    FireWall walls[10];                     /* 0x010 */
    float emission;                         /* 0x060 */
    int wallCount;                          /* 0x064 */
    VEC2 prediction;                        /* 0x068 */
    VortexData vortex;                      /* 0x070 */
    int windTimer;                          /* 0x364 */
    int sound;                              /* 0x368 */
} WindFireData;

typedef struct KingpinContext {
    char pad_00[0xC];
    WindFireData *data;                     /* 0x0C */
    Moby *moby;                             /* 0x10 */
} KingpinContext;

typedef struct WindFireAttack {
    int unk_00;                             /* 0x00 */
    KingpinContext *context;                /* 0x04 */
} WindFireAttack;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Rand01(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return Rand01() * range + min;
}

static __inline__ float SinFromCos(float c)
{
    float square = 1.0f - c * c;

    return sqrtf(square);
}

void SetupNewPrediction__14WindFireAttack(WindFireAttack *self)
{
    WindFireData *data = self->context->data;
    float chance = Rand01();
    float angle;
    float c;
    float s;

    if (chance < 0.6f) {
        angle = RandRange(-0.174532935f, 0.174532935f);
    } else if (chance < 0.8f) {
        angle = -RandRange(0.174532935f, 0.785398163f);
    } else {
        angle = RandRange(0.174532935f, 0.785398163f);
    }
    c = cosf(angle);
    s = SinFromCos(c);
    if (angle < 0.0f) {
        s = -s;
    }
    data->prediction.y = c;
    data->prediction.x = s;
}
