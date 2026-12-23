/* Update__23SensorDogState_JumpDownf -- 1532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the sensor dog's jump down: it walks to the edge, falls along an arc
 * towards the landing point, then joins its enemy controller and the world
 * grid and plays its landing.
 */

typedef struct VEC2 { float x, z; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby Moby;

typedef struct AnimTranslator { char pad_00[0x68]; } AnimTranslator;
typedef struct CollSurfaceInfo { char pad_00[0x20]; } CollSurfaceInfo;
typedef struct WorldGrid { char pad_00[0x68]; } WorldGrid;

typedef struct SpringParams {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
} SpringParams;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} Navigate;

typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct SensorDogContent {
    char pad_00[8];
    WorldGridIntersectResult link;  /* 0x08 */
    int controllerSlot;             /* 0x10 */
    int anim;                       /* 0x14 */
    char pad_18[4];
    AnimTranslator translator;      /* 0x1C */
} SensorDogContent;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char unk_4B;           /* 0x4B */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    Navigate *params;               /* 0x54 */
    SensorDogContent *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct JumpPath {
    int count;                      /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} JumpPath;

typedef struct JumpDownData {
    JumpPath *path;                 /* 0x00 */
    VEC2 dir;                       /* 0x04 */
    int step;                       /* 0x0C */
    float turnAngle;                /* 0x10 */
    float turnSpeed;                /* 0x14 */
    float fallSpeed;                /* 0x18 */
    float speed;                    /* 0x1C */
    int airFrames;                  /* 0x20 */
} JumpDownData;

typedef struct JumpDownConfig {
    float gravity;                  /* 0x00 */
    SpringParams turn;              /* 0x04 */
    int airFrames;                  /* 0x10 */
} JumpDownConfig;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpDownData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SensorDogState_JumpDown {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} SensorDogState_JumpDown;

extern const JumpDownConfig D_L01_002ADC48;
extern WorldGrid G_dynaGrid[];

extern float sqrtf(float x);
extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *angle, float *speed, const VEC3 *dir, const SpringParams *params);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);

static __inline__ void Add(VEC4 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SubtractFlat(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void DirectionFlat(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ float DotFlat(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float LengthFlat(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void NormalizeFlatOr(VEC4 *v, const VEC4 *fallback)
{
    float len2 = v->x * v->x + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f) {
        v->x = fallback->x;
        v->z = fallback->z;
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->z = inv * v->z;
    }
}

static __inline__ void ScaleFlat(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->z = scale * v->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* Boxes wider than 8 units go to the second grid. */
static __inline__ int GetGridIndex(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes, int index)
{
    link->grid = index;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[index], link, min, max,
        attributes);
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->unk_0C != 0 ? 0x80 : 0);
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->unk_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void Link(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        AddToGrid(link, &min, &max, attributes, GetGridIndex(&min, &max));
}

void Update__23SensorDogState_JumpDownf(SensorDogState_JumpDown *self, float dt)
{
    Moby *moby = self->machine->moby;
    JumpDownData *data = self->machine->data;
    Navigate *params = moby->params;
    SensorDogContent *content = moby->state;
    VEC4 *point = &data->path->points[data->step];

    if (data->step == 1) {
        Add(&moby->matrix.row[3], AnimTranslator_GetFrameTrans__FP14AnimTranslator(&content->translator));
        GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.row[3], 0.2f, 0, 1);
        {
            VEC2 offset;

            SubtractFlat(&offset, point, &moby->matrix.row[3]);
            if (DotFlat(&offset, &data->dir) <= 0.0f) {
                VEC3 jump;
                float time;

                data->step = 2;
                content->anim = 8;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
                data->fallSpeed = 0.0f;
                Subtract(&jump, point + 1, &moby->matrix.row[3]);
                time = sqrtf(jump.y * -2.0f / D_L01_002ADC48.gravity);
                data->speed = LengthFlat(&jump) / time;
                data->airFrames = D_L01_002ADC48.airFrames;
                data->turnAngle = 0.0f;
                data->turnSpeed = 0.0f;
            }
        }
    } else if (data->step == 2) {
        VEC4 dir;
        VEC4 move;
        VEC4 moveDir;
        CollSurfaceInfo info;
        float length;
        float distance;

        if (content->anim == 8 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            content->anim = 9;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.125f, 0, 1, 0.0f);
        }
        dir.y = 0.0f;
        dir.w = 1.0f;
        DirectionFlat(&dir, point, &moby->matrix.row[3]);
        NormalizeFlatOr(&dir, &moby->matrix.row[2]);
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->matrix, &data->turnAngle, &data->turnSpeed, (const VEC3 *)&dir, &D_L01_002ADC48.turn);
        data->fallSpeed -= D_L01_002ADC48.gravity;
        move.y = data->fallSpeed;
        ScaleFlat(&move, &moby->matrix.row[2], data->speed);
        length = Length(&move);
        Scale(&moveDir, &move, 1.0f / length);
        {
            VEC4 *pos = &moby->matrix.row[3];

            data->airFrames--;
            if (data->airFrames <= 0
                && MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, (const VEC3 *)pos, (const VEC3 *)&moveDir, length, 0x38, 0, 0, 0)) {
                AddScaled(pos, &moveDir, distance);
                content->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, moby, params, 0.5f, 0.5f);
                Link(&content->link, GetGridAttributes(moby) | 0x10);
                data->step = 3;
                content->anim = 10;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.125f, 0, 1, 0.0f);
            } else {
                Add(pos, (const VEC3 *)&move);
            }
        }
    }
}
