/* GCSPICKUP_Emit__F12GCS_PickupIDPC4VEC3fi -- 1720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the glow particles of a pickup: each starts around the given position,
 * inside a sphere, and curves toward a random point of a disc facing away from
 * the pickup's target, with its own size, phase and spin.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { VEC3 row[3]; } MATRIX3;
typedef struct { VEC3 row[4]; } MATRIX43;

typedef struct GCSPICKUP_Config {
    float life;                             /* 0x00 */
    float size0, size1;                     /* 0x04 */
    int unk_0C;
    float spin0, spin1;                     /* 0x10 */
    float radius0, radius1;                 /* 0x18 */
    float invLife;                          /* 0x20 */
    float sizeRange;                        /* 0x24 */
    float spinRange;                        /* 0x28 */
    float radiusRange;                      /* 0x2C */
} GCSPICKUP_Config;

typedef struct GCSPICKUP_Group {
    char pad_00[0x14];
    const GCSPICKUP_Config *config;         /* 0x14 */
    int unk_18;
    int unk_1C;
    VEC3 target;                            /* 0x20 */
    char pad_2C[0x10];
} GCSPICKUP_Group;

typedef struct GCSPICKUP_Def {
    char pad_00[8];
    VEC3 offset;                            /* 0x08 */
    float speed0, speed1;                   /* 0x14 */
    char pad_1C[0x60];
} GCSPICKUP_Def;

typedef struct GCSPICKUP_Particle {
    float time;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 start;                             /* 0x10 */
    VEC3 control;                           /* 0x1C */
    float axisX, axisY;                     /* 0x28 */
    float spinCos, spinSin;                 /* 0x30 */
} GCSPICKUP_Particle;

extern GCSPICKUP_Group D_L24_003A5ABC[];
extern GCSPICKUP_Def D_L24_0035D1A0[];
extern MATRIX43 D_L24_003A30A8;

extern float sqrtf(float x);
extern float cosf(float x);
extern float floorf(float x);
extern int rand(void);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern GCSPICKUP_Particle *PAR_Emit__FPiP9PAR_Groupi(int *count, GCSPICKUP_Group *group, int wanted);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void VEC_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void VEC_Sub(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void VEC_NormalizeOr(VEC3 *dst, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.536743e-07f) {
        VEC_Copy(dst, fallback);
    } else {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        VEC_Set(dst, scale * v->x, scale * v->y, scale * v->z);
    }
}

static __inline__ void LookAt(MATRIX3 *m, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->row[0], &m->row[1], forward);
    VEC_Copy(&m->row[2], forward);
}

static __inline__ const VEC3 *Row(const MATRIX43 *m, int i)
{
    return &m->row[i];
}

void GCSPICKUP_Emit__F12GCS_PickupIDPC4VEC3fi(int id, const VEC3 *pos, float scale, int wanted)
{
    MATRIX3 basis;
    VEC3 delta;
    VEC3 forward;
    int count;
    GCSPICKUP_Group *group = &D_L24_003A5ABC[id];
    const GCSPICKUP_Config *config = group->config;
    float speedMin = scale * D_L24_0035D1A0[id].speed0;
    float sizeMin = config->size0;
    float sizeRange = config->sizeRange;
    float spinMin = config->spin0;
    float spinRange = config->spinRange;
    float radiusMin = config->radius0;
    float radiusRange = config->radiusRange;
    float speedRange = (scale * D_L24_0035D1A0[id].speed1 - speedMin) * 4.656613e-10f;
    float invCount, step, time;

    VEC_Sub(&delta, pos, &group->target);
    VEC_NormalizeOr(&forward, &delta, Row(&D_L24_003A30A8, 2));
    LookAt(&basis, &forward);
    invCount = 1.0f / wanted;
    time = 1.0f - config->invLife;
    step = config->invLife * invCount;
    rand();
    while (wanted > 0) {
        GCSPICKUP_Particle *first = PAR_Emit__FPiP9PAR_Groupi(&count, group, wanted);
        GCSPICKUP_Particle *p;
        GCSPICKUP_Particle *end;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float value;
            float size, speed, height, turn, phase, spin, radius, angle;
            float cosTurn, sinTurn, ring, dirX, dirY;
            float cosAngle, sinAngle, left, up;
            float offX, offY, offZ, moveX, moveY, moveZ;
            float startX, startY, startZ, controlX, controlY, controlZ;
            float cosPhase, sinPhase, cosSpin, sinSpin;

            value = rand();
            size = sizeMin + sizeRange * value;
            value = rand();
            speed = speedMin + speedRange * value;
            value = rand();
            height = value * (2.0f * 4.656613e-10f) + -1.0f;
            value = rand();
            turn = value * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            value = rand();
            phase = value * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            value = rand();
            spin = spinMin + spinRange * value;
            value = rand();
            radius = radiusMin + radiusRange * value;
            value = rand();
            angle = value * (6.2831855f * 4.656613e-10f) + -3.1415927f;
            cosTurn = cosf(turn);
            sinTurn = SineOf(turn, cosTurn);
            ring = sqrtf(1.0f - height * height);
            dirX = cosTurn * ring;
            dirY = sinTurn * ring;
            cosAngle = cosf(angle);
            sinAngle = SineOf(angle, cosAngle);
            left = sinAngle * radius;
            up = cosAngle * radius;
            offX = basis.row[0].x * up + basis.row[1].x * left;
            offY = basis.row[0].y * up + basis.row[1].y * left;
            offZ = basis.row[0].z * up + basis.row[1].z * left;
            moveX = dirX * speed;
            moveY = dirY * speed;
            moveZ = height * speed;
            startX = pos->x + moveX;
            startY = pos->y + moveY;
            startZ = pos->z + moveZ;
            controlX = 2.0f * (startX + offX) - moveX;
            controlY = 2.0f * (startY + offY) - moveY;
            controlZ = 2.0f * (startZ + offZ) - moveZ;
            value = rand();
            spin *= 1.0f - 2.0f * floorf(value * 4.656613e-10f + 0.5f);
            cosPhase = cosf(phase);
            sinPhase = SineOf(phase, cosPhase);
            cosSpin = cosf(spin);
            sinSpin = SineOf(spin, cosSpin);
            p->time = time;
            VEC_Set(&p->pos, startX, startY, startZ);
            p->axisX = cosPhase * size;
            p->axisY = sinPhase * size;
            p->spinCos = cosSpin;
            p->spinSin = sinSpin;
            VEC_Set(&p->start, startX, startY, startZ);
            VEC_Set(&p->control, controlX, controlY, controlZ);
            time += step;
        }
        wanted -= count;
    }
}
