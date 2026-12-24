/* GCS_EnemyMissileEmit__FP27GCS_EnemyMissileActorTroupePC4VEC3T1 -- 1436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches an enemy missile at a position along a direction. The missile flies
 * on a random spiral made of a main turn and two smaller ones; its tip, sound
 * and visible object are set up here.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct GCS_MissileInfo GCS_MissileInfo;

typedef struct GCSSOUND_Handle {
    char pad_00[0x10];
} GCSSOUND_Handle;

struct ApeObj;

typedef struct ApeObjHook {
    char pad_00[0x50];
    short cloneOffset;              /* 0x50 */
    char pad_52[2];
    struct ApeObj *(*clone)(void *self, int flags); /* 0x54 */
} ApeObjHook;

typedef struct ApeObj {
    char pad_00[0x0C];
    const ApeObjHook *hook;         /* 0x0C */
} ApeObj;

typedef struct GCS_MissileModel {
    char pad_00[0x10];
    ApeObj *object;                 /* 0x10 */
} GCS_MissileModel;

typedef struct GCS_EnemyMissileConfig {
    char pad_00[0x0C];
    float scale;                    /* 0x0C */
    char pad_10[0x24];
    float radiusMin;                /* 0x34 */
    float radiusMax;                /* 0x38 */
    float spinMin;                  /* 0x3C */
    float spinMax;                  /* 0x40 */
    float wobbleRadiusMin;          /* 0x44 */
    float wobbleRadiusMax;          /* 0x48 */
    float wobbleSpinMin;            /* 0x4C */
    float wobbleSpinMax;            /* 0x50 */
    char pad_54[8];
    float life;                     /* 0x5C */
    char pad_60[8];
    int sound;                      /* 0x68 */
} GCS_EnemyMissileConfig;

typedef struct GCS_EnemyMissileActorTroupe {
    char pad_00[0x1C];
    const GCS_MissileModel *model;  /* 0x1C */
    char pad_20[4];
    const GCS_EnemyMissileConfig *config; /* 0x24 */
    char pad_28[8];
    float length;                   /* 0x30 */
} GCS_EnemyMissileActorTroupe;

typedef struct GCS_MissileWobble {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float spinCos;                  /* 0x08 */
    float spinSin;                  /* 0x0C */
} GCS_MissileWobble;

typedef struct GCS_EnemyMissileActor {
    MATRIX3 frame;                  /* 0x00 */
    VEC3 position;                  /* 0x24 */
    VEC3 center;                    /* 0x30 */
    float scale;                    /* 0x3C */
    VEC3 tip;                       /* 0x40 */
    void *trail;                    /* 0x4C */
    unsigned char unk_50;           /* 0x50 */
    char pad_51[3];
    float spinCos;                  /* 0x54 */
    float spinSin;                  /* 0x58 */
    float radius;                   /* 0x5C */
    float life;                     /* 0x60 */
    GCS_MissileWobble wobble[2];    /* 0x64 */
    const GCS_MissileInfo *info;    /* 0x84 */
    GCSSOUND_Handle sound;          /* 0x88 */
    ApeObj *object;                 /* 0x98 */
} GCS_EnemyMissileActor;

extern const GCS_MissileInfo D_L24_0025C750;

extern GCS_EnemyMissileActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, GCS_EnemyMissileActorTroupe *troupe, int wanted);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(
    int source, const VEC3 *pos, GCSSOUND_Handle *sound, unsigned char loop, unsigned char force);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Builds a frame around a forward axis. */
static __inline__ void MakeLookAt(MATRIX3 *out, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&out->row[0], &out->row[1], forward);
    Copy(&out->row[2], forward);
}

/* A random number from 0 to 1. */
static __inline__ float Random(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ void SinCos(float *sine, float *cosine, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

/* Brings an angle back between -pi and pi. */
static __inline__ void WrapAngle(float *angle)
{
    if (*angle > 3.1415927410125732f)
        *angle -= 6.2831854820251465f;
    else if (*angle < -3.1415927410125732f)
        *angle += 6.2831854820251465f;
}

void GCS_EnemyMissileEmit__FP27GCS_EnemyMissileActorTroupePC4VEC3T1(
    GCS_EnemyMissileActorTroupe *troupe, const VEC3 *position, const VEC3 *direction)
{
    const GCS_EnemyMissileConfig *config = troupe->config;
    VEC3 start;
    int count;
    GCS_EnemyMissileActor *missile = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, 1);

    if (count != 0) {
        float length = troupe->length;
        int bits;
        int turn;
        int side;
        float spin;
        float x;
        float y;
        unsigned int i;

        AddScaled(&start, position, direction, -length);
        missile->scale = 1.0f;
        missile->trail = 0;
        MakeLookAt(&missile->frame, direction);
        Copy(&missile->center, &start);
        Copy(&missile->position, &start);
        missile->unk_50 = 1;
        missile->info = &D_L24_0025C750;
        missile->life = config->life;
        bits = rand() >> 15;
        turn = (bits & 1) * 2;
        spin = RandomRange(config->spinMin, config->spinMax) * (1 - turn);
        missile->radius = config->scale * RandomRange(config->radiusMin, config->radiusMax);
        SinCos(&missile->spinSin, &missile->spinCos, spin);
        side = 1 - (bits & 2);
        for (i = 0; i < 2; i++) {
            float phase = RandomRange(-3.1415927410125732f, 3.1415927410125732f);
            float wobbleSpin = RandomRange(config->wobbleSpinMin, config->wobbleSpinMax) * side;
            float radius = config->scale * RandomRange(config->wobbleRadiusMin, config->wobbleRadiusMax);
            float sine;
            float cosine;

            SinCos(&sine, &cosine, phase);
            missile->wobble[i].x = cosine * radius;
            missile->wobble[i].y = sine * radius;
            wobbleSpin -= spin;
            WrapAngle(&wobbleSpin);
            SinCos(&missile->wobble[i].spinSin, &missile->wobble[i].spinCos, wobbleSpin);
        }
        x = 0.0f;
        y = 0.0f;
        for (i = 0; i < 2; i++) {
            x += missile->wobble[i].x;
            y += missile->wobble[i].y;
        }
        {
            float upX = missile->frame.row[0].x;
            float upY = missile->frame.row[0].y;
            float upZ = missile->frame.row[0].z;
            float leftX = missile->frame.row[1].x;
            float leftY = missile->frame.row[1].y;
            float leftZ = missile->frame.row[1].z;
            float forwardX = missile->frame.row[2].x;
            float forwardY = missile->frame.row[2].y;
            float forwardZ = missile->frame.row[2].z;
            float across = missile->radius + x;

            Set(&missile->tip,
                missile->center.x + across * upX + y * leftX + forwardX * length,
                missile->center.y + across * upY + y * leftY + forwardY * length,
                missile->center.z + across * upZ + y * leftZ + forwardZ * length);
        }
        GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(&missile->sound);
        GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(
            config->sound, &missile->position, &missile->sound, 0, 0);
        missile->object = troupe->model->object->hook->clone(
            (char *)troupe->model->object + troupe->model->object->hook->cloneOffset, 5);
        SetVisible__6ApeObjbT1(missile->object, 1, 0);
    }
}
