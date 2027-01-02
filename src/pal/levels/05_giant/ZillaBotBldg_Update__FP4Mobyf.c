/* ZillaBotBldg_Update__FP4Mobyf -- 1288 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a thrown building along its arc, tumbling, until it lands and explodes; a
 * wrecked one gives off sparks for a while and is then destroyed.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MU_EstParabolaInterpolator {
    float unk_00;
    float unk_04;
} MU_EstParabolaInterpolator;

typedef struct BldgState {
    char pad_00[0x8];
    MU_EstParabolaInterpolator path; /* 0x08 */
    VEC3 velocity;                  /* 0x10 */
    char pad_1C[0xC];
    VEC3 start;                     /* 0x28 */
    float time;                     /* 0x34 */
    float speed;                    /* 0x38 */
} BldgState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BldgState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const VEC3 D_L05_00239128;
extern unsigned int g_frameCount;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float MU_EstParabolaInterpolatorUpdate__FP26MU_EstParabolaInterpolatorfPC4VEC3T2fff(
    MU_EstParabolaInterpolator *path, float speed, const VEC3 *velocity, const VEC3 *acceleration,
    float start, float end, float deltaTime);
extern void ZillaBotBldg_Explode__FP4Moby(Moby *self);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void NormalizeAxes(MATRIX4 *m)
{
    Normalize(&m->right);
    Normalize(&m->up);
    Normalize(&m->forward);
}

/* Position on an arc after a time. */
static __inline__ void GetArcPoint(VEC3 *out, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float t)
{
    float half = 0.5f * t * t;

    float x = start->x + velocity->x * t + acceleration->x * half;
    float y = start->y + velocity->y * t + acceleration->y * half;
    float z = start->z + velocity->z * t + acceleration->z * half;

    out->x = x;
    out->y = y;
    out->z = z;
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* Picks a random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float cosine;
    float sine;
    float ring;

    out->z = rand() * (1.0f / 1073741824.0f) - 1.0f;
    angle = rand() * (3.1415927f / 1073741824.0f) - 3.1415927f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

/* out = base + v * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *v, float scale)
{
    out->x = base->x + v->x * scale;
    out->y = base->y + v->y * scale;
    out->z = base->z + v->z * scale;
}

/* Turns a matrix about an axis and removes any stretch. */
static __inline__ void RotateAxis(MATRIX4 *m, const VEC3 *axis, float angle)
{
    MATRIX3 rotation;

    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, axis, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(m, m, &rotation);
    NormalizeAxes(m);
}

void ZillaBotBldg_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    BldgState *state = self->state;

    if (self->mode == 2) {
        float t = MU_EstParabolaInterpolatorUpdate__FP26MU_EstParabolaInterpolatorfPC4VEC3T2fff(
            &state->path, state->speed, &state->velocity, &D_L05_00239128, 0.0f, state->time, deltaTime);

        GetArcPoint((VEC3 *)&self->matrix.pos, &state->start, &state->velocity, &D_L05_00239128, t);
        if (self->matrix.pos.y <= 0.0f || t == state->time) {
            ZillaBotBldg_Explode__FP4Moby(self);
        }
        RotateAxis(&self->matrix, (const VEC3 *)&self->matrix.up, 0.4f);
    } else if (self->mode == 3) {
        self->timer += 1.0f / 25.0f;
        if (self->timer <= 1.0f) {
            if ((g_frameCount & 15) == 0) {
                VEC3 pos;

                RandomDirection(&pos);
                if (pos.y < 0.0f) {
                    pos.y = -pos.y;
                }
                AddScaled(&pos, (const VEC3 *)&self->matrix.pos, &pos, 4.0f);
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(3, &pos);
            }
        } else {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
