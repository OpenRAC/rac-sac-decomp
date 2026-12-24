/* GCS_EnemyBombEmit__FP19GCS_EnemyBombTroupePC4VEC3T1 -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches an enemy bomb at a position along a direction. The bomb starts one
 * radius behind the point and gets a random spin to either side.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct GCS_BombInfo GCS_BombInfo;

typedef struct GCS_EnemyBombConfig {
    char pad_00[0x34];
    float spinMin;                  /* 0x34 */
    float spinMax;                  /* 0x38 */
} GCS_EnemyBombConfig;

typedef struct GCS_EnemyBombTroupe {
    char pad_00[0x24];
    const GCS_EnemyBombConfig *config; /* 0x24 */
    char pad_28[8];
    float radius;                   /* 0x30 */
} GCS_EnemyBombTroupe;

typedef struct GCS_EnemyBombActor {
    MATRIX3 frame;                  /* 0x00 */
    VEC3 position;                  /* 0x24 */
    float scale;                    /* 0x30 */
    VEC3 tip;                       /* 0x34 */
    VEC3 normal;                    /* 0x40 */
    unsigned char unk_4C;           /* 0x4C */
    unsigned char unk_4D;           /* 0x4D */
    char pad_4E[2];
    float spinCos;                  /* 0x50 */
    float spinSin;                  /* 0x54 */
    const GCS_BombInfo *info;       /* 0x58 */
    float random[2];                /* 0x5C */
} GCS_EnemyBombActor;

extern const GCS_BombInfo D_L24_0025ACD0;

extern GCS_EnemyBombActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, GCS_EnemyBombTroupe *troupe, int wanted);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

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

void GCS_EnemyBombEmit__FP19GCS_EnemyBombTroupePC4VEC3T1(
    GCS_EnemyBombTroupe *troupe, const VEC3 *position, const VEC3 *direction)
{
    const GCS_EnemyBombConfig *config = troupe->config;
    VEC3 start;
    int count;
    GCS_EnemyBombActor *bomb = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, 1);

    if (count != 0) {
        float radius = troupe->radius;
        int turn;
        float spin;
        float forwardX;
        float forwardY;
        float forwardZ;
        unsigned int i;

        AddScaled(&start, position, direction, -radius);
        bomb->scale = 1.0f;
        MakeLookAt(&bomb->frame, direction);
        Copy(&bomb->position, &start);
        bomb->unk_4C = 1;
        bomb->unk_4D = 0;
        bomb->info = &D_L24_0025ACD0;
        turn = ((rand() >> 15) & 1) * 2;
        spin = RandomRange(config->spinMin, config->spinMax) * (1 - turn);
        SinCos(&bomb->spinSin, &bomb->spinCos, spin);
        forwardX = bomb->frame.row[2].x;
        forwardY = bomb->frame.row[2].y;
        forwardZ = bomb->frame.row[2].z;
        Set(&bomb->tip, bomb->position.x + forwardX * radius,
            bomb->position.y + forwardY * radius,
            bomb->position.z + forwardZ * radius);
        Set(&bomb->normal, -forwardX, -forwardY, -forwardZ);
        for (i = 0; i < 2; i++)
            bomb->random[i] = Random();
    }
}
