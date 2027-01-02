/* CalculateTargetBombPosition__10BombAttackP4VEC3 -- 1588 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Picks where the next bomb lands so that every three bombs form a triangle around
 * the predicted player position. The first bomb goes beside that position, each
 * second one near the closest bomb, and each third one closes the triangle and
 * records its three corners.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct Predictor {
    char pad_00[0x3C];
} Predictor;

typedef struct PredictorConstraints PredictorConstraints;

typedef struct PLAYER {
    char pad_000[0x240];
    float groundHeight;             /* 0x240 */
    char pad_244[0x2FC - 0x244];
    Predictor predictor;            /* 0x2FC */
    char pad_338[0xAB0 - 0x338];
    PredictorConstraints *constraints; /* 0xAB0 */
} PLAYER;

typedef struct BombAttackData {
    Moby **links[30];               /* 0x0000 */
    char pad_0078[0x19CC - 0x78];
    int linkCount;                  /* 0x19CC */
    char pad_19D0[8];
    Moby *bombs[21];                /* 0x19D8 */
    Moby *nearestBomb;              /* 0x1A2C */
    char pad_1A30[0x1A58 - 0x1A30];
    int nearestIndex;               /* 0x1A58 */
    int timer;                      /* 0x1A5C */
    int bombCount;                  /* 0x1A60 */
    unsigned char throwing;         /* 0x1A64 */
    unsigned char thrown;           /* 0x1A65 */
} BombAttackData;

typedef struct StateContext {
    char pad_00[0xC];
    BombAttackData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct BombAttack {
    int unk_00;
    StateContext *context;          /* 0x04 */
} BombAttack;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const VEC3 D_L30_002961B8;

extern float sqrtf(float x);
extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const Predictor *self, VEC2 *position, unsigned int frames, const PredictorConstraints *limits);
extern VEC3 *NefariousBomb_GetEndPos__FP4Moby(Moby *moby);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);

static __inline__ void SetVec(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddVec(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void SubVec(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void ScaleVec(VEC3 *out, const VEC3 *a, float scale)
{
    out->x = a->x * scale;
    out->y = a->y * scale;
    out->z = a->z * scale;
}

static __inline__ void MultiplyVec(VEC3 *out, float scale, const VEC3 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    SetVec(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float Normalize(VEC3 *v)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(square);
    scale = 1.0f / length;
    ScaleVec(v, v, scale);
    return length;
}

static __inline__ int IsNearZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ const float *Clamp(const float *value, const float *min, const float *max)
{
    if (*value < *min)
        return min;
    if (*max < *value)
        return max;
    return value;
}

static __inline__ float ClampFloat(float value, float min, float max)
{
    return *Clamp(&value, &min, &max);
}

static __inline__ float SideFromHeight(float height, float cosine)
{
    return height / cosine;
}

void CalculateTargetBombPosition__10BombAttackP4VEC3(BombAttack *self, VEC3 *out)
{
    BombAttackData *data = self->context->data;
    Moby *moby = self->context->moby;
    VEC2 predicted;
    VEC3 target;
    VEC3 dir;

    Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(&g_pActivePlayer->predictor, &predicted, 32, g_pActivePlayer->constraints);
    SetVec(&target, predicted.x, g_pActivePlayer->groundHeight, predicted.z);

    if (data->bombCount == 0) {
        SubVec(&dir, &moby->pos, &target);
        Normalize(&dir);
        ScaleVec(&dir, &dir, 3.46410155f);
        AddVec(out, &target, &dir);
    } else {
        unsigned char isSecond = data->bombCount % 2 == 1;
        VEC3 offset;
        VEC3 side;
        VEC3 rotated;

        if (isSecond) {
            float nearest = 99999.0f;
            int i;

            for (i = 0; i < data->bombCount; i++) {
                float distance = DistanceSquared(NefariousBomb_GetEndPos__FP4Moby(data->bombs[i]), &target);

                if (distance < nearest) {
                    nearest = distance;
                    data->nearestBomb = data->bombs[i];
                    data->nearestIndex = i;
                }
            }
        }

        SubVec(&dir, &target, NefariousBomb_GetEndPos__FP4Moby(data->nearestBomb));
        if (isSecond) {
            float length = Normalize(&dir);
            unsigned char isAtBomb = IsNearZero(length);

            if (!isAtBomb) {
                float distance = ClampFloat(SideFromHeight(length + 1.0f, 0.866025388f), 8.0f, 10.0f);

                MultiplyVec(&offset, distance, &dir);
                VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&offset, &offset, 0.52359879f);
                AddVec(out, NefariousBomb_GetEndPos__FP4Moby(data->nearestBomb), &offset);
            } else {
                offset = D_L30_002961B8;
                AddVec(out, &target, &offset);
            }
        } else {
            Moby *previous = data->bombs[data->bombCount - 1];

            SubVec(&offset, NefariousBomb_GetEndPos__FP4Moby(data->nearestBomb), NefariousBomb_GetEndPos__FP4Moby(previous));
            Cross(&side, &offset, &G_UpVector);
            if (Dot(&side, &dir) < 0.0f)
                VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&rotated, &offset, 1.04719758f);
            else
                VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&rotated, &offset, 5.23598766f);
            AddVec(out, NefariousBomb_GetEndPos__FP4Moby(previous), &rotated);

            data->links[data->linkCount++] = &data->bombs[data->nearestIndex];
            data->links[data->linkCount++] = &data->bombs[data->bombCount - 1];
            data->links[data->linkCount++] = &data->bombs[data->bombCount];
        }
    }
}
