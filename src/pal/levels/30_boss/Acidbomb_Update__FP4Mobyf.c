/* Acidbomb_Update__FP4Mobyf -- 1824 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a flying acid bomb, bursts it when it meets the floor, another object
 * or the end of its life, and draws its trail; a burst bomb keeps doing damage
 * until its time is over.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct { unsigned int word_00, word_04; } SOUND_ASSET_HANDLE;

struct AcidbombState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00, position in the last row */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    struct AcidbombState *state;            /* 0x58 */
} Moby;

typedef struct AcidbombState {
    Moby *owner;                            /* 0x00 */
    float spin;                             /* 0x04 */
    float gravity;                          /* 0x08 */
    float life;                             /* 0x0C */
    VEC4 velocity;                          /* 0x10 */
    VEC4 axis;                              /* 0x20 */
    char pad_30[4];
    float trailTime;                        /* 0x34 */
    int hitSomething;                       /* 0x38 */
    int sound;                              /* 0x3C */
} AcidbombState;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    char pad_0C[4];
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

typedef struct LineParticle {
    char pad_00[0x2C];
    float unk_2C;                           /* 0x2C */
} LineParticle;

extern VEC3 G_UpVector;
extern const VEC4 G_ZeroVector;
extern int G_invalidSoundHandle;
extern const SOUND_ASSET_HANDLE D_L30_0039DB30;

extern int rand(void);
extern float sqrtf(float x);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch,
    int b, float dist, unsigned char c, int d);
extern void Acidbomb_HandleDamage__FP4Mobyf(Moby *moby, float amount);
extern void Acidbomb_Explode__FP4Moby(Moby *moby);
extern void Acidbomb_SetupDamageState__FP4Mobyff(Moby *moby, float height, float amount);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int COL_FindClosestFloorTriangle__FRC4VEC3Pf(const VEC3 *pos, float *height);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8,
    unsigned int arg9);
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const VEC3 *center, float radius,
    int flags, int arg4, int arg5, int category, unsigned int arg7);
extern LineParticle *SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(
    int kind, const VEC4 *start, const VEC4 *end, float width, const VEC4 *velocity, unsigned int startColor,
    unsigned int endColor, float life, int arg9, int arg10, int blend, int texture, int arg13, int arg14);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(MATRIX4 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

#define POSITION(m) (&(m)->matrix.row[3])

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

/* Takes a step off a timer, which stops at zero. */
static __inline__ void CountDown(float *timer, float dt)
{
    float zero;

    *timer -= dt;
    zero = 0.0f;
    *timer = *Max(&zero, timer);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void AddTo(VEC4 *v, const VEC4 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

static __inline__ void Sub(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void ScaleTo(VEC4 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Moves a point back by one step. */
static __inline__ void StepBack(VEC3 *v, const VEC3 *step)
{
    float x = -step->x;
    float y = -step->y;
    float z = -step->z;

    v->x += x;
    v->y += y;
    v->z += z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(LengthSquared(v));
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    Set(v, v->x * scale, v->y * scale, v->z * scale);
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = LengthSquared(v);

    if (!(square < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(square);

        Scale(v, scale);
    }
}

void Acidbomb_Update__FP4Mobyf(Moby *self, float dt)
{
    AcidbombState *state = self->state;
    Moby *owner = state->owner;

    state->trailTime -= dt;
    CountDown(&state->life, dt);
    if (self->mode == 1) {
        if (state->hitSomething == 1) {
            if (state->sound == G_invalidSoundHandle)
                state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L30_0039DB30, 1.0f, 1.0f,
                    1, 1.0f, 0, 0);
            Acidbomb_HandleDamage__FP4Mobyf(self, 1.0f);
        }
        if (state->life <= 0.0f)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        VEC4 previous;
        VEC3 step;
        CollSurfaceInfo hit;
        VEC4 offset;
        float length;
        float distance;

        Copy4(&previous, POSITION(self));
        AddTo(POSITION(self), &state->velocity);
        state->velocity.y -= state->gravity;
        Sub(&step, POSITION(self), &previous);
        length = Length(&step);
        Normalize(&step);
        if (state->life <= 0.0f) {
            float height = 0.0f;

            if (COL_FindClosestFloorTriangle__FRC4VEC3Pf((const VEC3 *)POSITION(self), &height) < 0) {
                Acidbomb_Explode__FP4Moby(self);
                Acidbomb_HandleDamage__FP4Mobyf(self, 1.0f);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
            Acidbomb_SetupDamageState__FP4Mobyff(self, POSITION(self)->y - height, 1.0f);
            return;
        }
        {
            float below = 5.0f;

            hit.type = 0;
            Set((VEC3 *)&offset, -G_UpVector.x, -G_UpVector.y, -G_UpVector.z);
            if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&below, &hit,
                    (const VEC3 *)POSITION(self), (const VEC3 *)&offset, 10.0f, 0x828, 0, 0, 0) && hit.type != 0) {
                float limit = 5.0f;
                float drop = -*Min(&below, &limit);
                VEC3 center;
                Moby *target;

                AddScaled(&center, POSITION(self), &G_UpVector, drop);
                StepBack(&center, &step);
                target = MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(&center, 1.0f, 0x929,
                    0x101, 0x20, 1, 0);
                if (target != 0 && target != owner) {
                    Acidbomb_SetupDamageState__FP4Mobyff(self, POSITION(target)->y, 1.0f);
                    return;
                }
            }
        }
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &hit,
                (const VEC3 *)&previous, &step, length, 0x828, 0, 0, 0)
            && !(hit.type == 2 && hit.moby == owner)) {
            float travel = length * distance;

            if (travel > 0.11f)
                travel -= 0.1f;
            ScaleTo(&offset, &step, travel / length);
            Add(POSITION(self), &previous, &offset);
            Acidbomb_SetupDamageState__FP4Mobyff(self, POSITION(self)->y, 1.0f);
            return;
        }
        if (state->trailTime != 0.0f) {
            LineParticle *part;
            unsigned int color;

            Copy4(&offset, POSITION(self));
            offset.y -= 5.0f;
            color = ((RandomInt(191) + 64) << 24) | 0xFF;
            part = SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(1,
                POSITION(self), &offset, 0.1f, &G_ZeroVector, color, 0xFF, 1.0f, 1, 1, 1, 8, 0, 0);
            if (part != 0)
                part->unk_2C = 1.0f;
            color = RandomInt(3) == 0 ? 0x308080FF : 0xFF8080FF;
            part = SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(0,
                POSITION(self), &offset, 0.05f, &G_ZeroVector, color, 0x8080FF, 1.0f, 1, 1, 3, 8, 0, 0);
            if (part != 0)
                part->unk_2C = 0.5f;
            state->trailTime = 1.0f / 25.0f;
        }
        {
            MATRIX4 turn;

            VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(&turn, (const VEC3 *)&state->axis, state->spin);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&self->matrix, &turn, &self->matrix);
            self->matrix.row[2].w = self->matrix.row[0].w = self->matrix.row[1].w = 0.0f;
            self->matrix.row[3].w = 1.0f;
        }
    }
}
