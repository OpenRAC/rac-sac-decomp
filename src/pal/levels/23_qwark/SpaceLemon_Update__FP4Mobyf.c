/* SpaceLemon_Update__FP4Mobyf -- 3880 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a space lemon: it bounces and rolls up to the kudzu eye, waits there
 * for the player to stomp it, then squirts juice at the eye and fades away.
 * While it moves, the matrix of its trigger volume follows it.
 * The retail code clears the fourth components of that matrix's first two rows
 * twice in a row; both writes are kept.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 x;
    VEC3 y;
    VEC3 z;
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 x;
    VEC4 y;
    VEC4 z;
    VEC4 pos;
} MATRIX4;

#define START_SPEED (20.0f * (1.0f / 25.0f))
#define END_SPEED (4.0f / 25.0f)

typedef struct MATRIX43 {
    VEC3 x;
    VEC3 y;
    VEC3 z;
    VEC3 pos;
} MATRIX43;

struct Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                         /* 0x0F */
    const struct Moby *owner;                   /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct Trigger {
    char pad_00[4];
    MATRIX4 matrix;                             /* 0x04 */
    MATRIX4 inverse;                            /* 0x44 */
} Trigger;

typedef struct LemonState {
    WorldGridTransientLink link;                /* 0x00 */
    float dirX;                                 /* 0x18 */
    float dirZ;                                 /* 0x1C */
    float invDistance;                          /* 0x20 */
    float velocityY;                            /* 0x24 */
    float speed;                                /* 0x28 */
    float travelled;                            /* 0x2C */
    float bounce;                               /* 0x30 */
    Trigger *trigger;                           /* 0x34 */
} LemonState;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;                               /* 0x0C */
    int field_10;                               /* 0x10 */
    int field_14;                               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                            /* 0x04 */
    char pad_08[0x43];
    unsigned char field_4B;                     /* 0x4B */
} MobyType;

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long bits;                    /* 0xA0 */
} ApeObj;

typedef struct Moby {
    VEC4 right;                                 /* 0x00 */
    VEC4 forward;                               /* 0x10 */
    VEC4 up;                                    /* 0x20 */
    VEC3 pos;                                   /* 0x30 */
    float field_3C;                             /* 0x3C */
    MobyType *type;                             /* 0x40 */
    unsigned char form;                         /* 0x44 */
    unsigned char mode;                         /* 0x45 */
    unsigned char phase;                        /* 0x46 */
    char pad_47[5];
    ApeObj *object;                             /* 0x4C */
    char pad_50[8];
    LemonState *state;                          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                         /* 0x64 */
    char pad_68[4];
    unsigned int color;                         /* 0x6C */
    float timer;                                /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                                   /* 0x30 */
    char pad_3C[0x228];
    unsigned int field_264;                     /* 0x264 */
} PLAYER;

typedef struct SPARK_ConeEmitter {
    MATRIX43 matrix;                            /* 0x00 */
    float field_30;                             /* 0x30 */
    float field_34;                             /* 0x34 */
    float field_38;                             /* 0x38 */
    float field_3C;                             /* 0x3C */
    void *field_40;                             /* 0x40 */
} SPARK_ConeEmitter;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern WorldGrid G_dynaGrid[];
extern const VEC3 G_UpVector;
extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L23_002448E8;
extern char D_L23_002448F8[];
extern int D_L23_0020CB84;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *p0, VEC3 *p1, VEC3 *p2, VEC3 *p3, float *p4, CollSurfaceInfo *info, const VEC3 *centre, float radius, int a, int b, int c, unsigned int d, int e);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *dst, const MATRIX4 *m);
extern void VEC_MakeScaleMat__FP4VEC3N20fff(VEC3 *x, VEC3 *y, VEC3 *z, float sx, float sy, float sz);
extern void KudzuHelp_AlertLemonInPlace__Fv(void);
extern void KudzuHelp_AlertLemonKilled__Fv(void);
extern Moby *KudzuEye_GetMoby__Fv(void);
extern void KudzuEye_ReleaseLemonTrigger__FP7Trigger(Trigger *trigger);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void EmitParticles__FiPC17SPARK_ConeEmitteriff(int type, const SPARK_ConeEmitter *emitter, int count, float f0, float f1);
extern void ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int a, unsigned int b, VEC3 *dir, VEC3 *pos, Moby *source);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static __inline__ void Relink(WorldGridTransientLink *link, VEC3 *min, VEC3 *max, unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *self)
{
    const MobyForm *form = &self->type->forms[self->form];
    unsigned int attributes = (self->flags & 0x1420) | 1;

    if (form->field_0C != 0) {
        attributes |= 0x80;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void UpdateLink(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        Relink(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        Unlink(link);
    }
}

static __inline__ void MoveXZ(VEC3 *pos, const LemonState *state, float speed)
{
    pos->x += state->dirX * speed;
    pos->z += state->dirZ * speed;
}

static __inline__ int CollideSphere(VEC3 *out, VEC3 *normal, const VEC3 *centre, float radius)
{
    VEC4 points[2];
    CollSurfaceInfo info;
    float distance;

    return MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(out, normal, (VEC3 *)&points[0], (VEC3 *)&points[1], &distance, &info, centre, radius, 0x29, 0, 0, 0, 1);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float SmoothStep(float t)
{
    float square = t * t;

    return square * -2.0f * t + square * 3.0f;
}

static __inline__ float RollSpeed(float t)
{
    if (t <= 0.0001f) {
        return START_SPEED;
    }
    if (t >= 0.999f) {
        return END_SPEED;
    }
    return SmoothStep(t) * (END_SPEED - START_SPEED) + START_SPEED;
}

static __inline__ int SmoothLerpInt(int a, int b, float t)
{
    if (t <= 0.0001f) {
        return a;
    }
    if (t >= 0.999f) {
        return b;
    }
    return (int)(SmoothStep(t) * (float)(b - a)) + a;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-7f)) {
        float scale = 1.0f / sqrtf(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross((VEC3 *)&m->x, up, (VEC3 *)&m->z);
    m->x.w = 0.0f;
    Normalize((VEC3 *)&m->x);
    Cross((VEC3 *)&m->y, (VEC3 *)&m->z, (VEC3 *)&m->x);
    m->y.w = 0.0f;
}

static __inline__ void SetFourthColumn(MATRIX4 *m)
{
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void ScaleMatrix(MATRIX4 *out, const MATRIX4 *m, const VEC3 *scale)
{
    Scale((VEC3 *)&out->x, (VEC3 *)&m->x, scale->x);
    Scale((VEC3 *)&out->y, (VEC3 *)&m->y, scale->y);
    Scale((VEC3 *)&out->z, (VEC3 *)&m->z, scale->z);
    Copy4(&out->pos, &m->pos);
}

/* Places a matrix and points its forward axis at a target. */
static __inline__ void AimAt(MATRIX43 *m, const VEC3 *pos, const VEC3 *target)
{
    Copy(&m->pos, pos);
    Subtract(&m->z, target, &m->pos);
    Normalize(&m->z);
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis43(MATRIX43 *m, const VEC3 *up)
{
    Cross(&m->x, up, &m->z);
    Normalize(&m->x);
    Cross(&m->y, &m->z, &m->x);
}

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void MakeScale(MATRIX3 *m, float x, float y, float z)
{
    VEC_MakeScaleMat__FP4VEC3N20fff(&m->x, &m->y, &m->z, x, y, z);
}

static __inline__ void SetAlpha(ApeObj *object, float alpha)
{
    object->bits = (object->bits & 0xFFFE01FFFFFFFFFFULL) | ((unsigned long long)((int)(alpha * 255.0f) & 0xFF) << 41);
}

static __inline__ int IsNear(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

static __inline__ unsigned char Fade(int *value, float *timer, int from, int to, float step)
{
    unsigned char done;

    *timer += step;
    if (*timer > 1.0f) {
        *timer = 1.0f;
    }
    *value = SmoothLerpInt(from, to, *timer);
    done = IsNear(*timer, 1.0f);
    if (done) {
        return 1;
    }
    return 0;
}

void SpaceLemon_Update__FP4Mobyf(Moby *self, float dt)
{
    LemonState *state = self->state;

    if (self->mode == 0) {
        if (self->phase == 0) {
            float t;

            self->timer += 1.0f / 25.0f;
            state->velocityY += -0.03f;
            MoveXZ(&self->pos, state, state->speed);
            state->travelled += state->speed;
            self->pos.y += state->velocityY;
            UpdateLink(&state->link, GetGridAttributes(self));
            t = state->travelled * state->invDistance;
            {
                VEC3 normal;

                if (self->timer >= 0.3f && (unsigned char)CollideSphere(&self->pos, &normal, &self->pos, 1.6f)) {
                    if (state->velocityY <= 0.0f) {
                        if (state->bounce <= 0.0f) {
                            state->bounce = -state->velocityY;
                        }
                        state->velocityY = Lerp(state->bounce, state->bounce * 0.2f, t);
                        state->speed = RollSpeed(t);
                    }
                }
                if (t >= 1.0f) {
                    self->phase = 1;
                    state->travelled = 0.0f;
                }
                {
                    MATRIX3 rotation;

                    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->right, Lerp(0.3f, 0.1f, t));
                    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3((MATRIX4 *)self, (MATRIX4 *)self, &rotation);
                }
            }
        } else if (self->phase == 1) {
            MoveXZ(&self->pos, state, END_SPEED);
            state->travelled += END_SPEED;
            UpdateLink(&state->link, GetGridAttributes(self));
            {
                MATRIX3 rotation;

                VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->right, 0.1f);
                VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3((MATRIX4 *)self, (MATRIX4 *)self, &rotation);
            }
            if (state->travelled >= 4.0f) {
                KudzuHelp_AlertLemonInPlace__Fv();
                self->mode = 1;
            }
        }
        {
            MATRIX4 m;
            Trigger *trigger;

            Cross((VEC3 *)&m.z, (VEC3 *)&self->right, &G_UpVector);
            Normalize((VEC3 *)&m.z);
            BuildBasis(&m, &G_UpVector);
            Copy((VEC3 *)&m.pos, &self->pos);
            SetFourthColumn(&m);
            trigger = state->trigger;
            ScaleMatrix(&trigger->matrix, &m, &D_L23_002448E8);
            VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&trigger->inverse, &trigger->matrix);
        }
    } else if (self->mode == 1) {
        PLAYER *player = g_pActivePlayer;

        if (DistanceSquaredXZ(&self->pos, &player->pos) <= 1.3f * 1.3f && (player->field_264 & 2)) {
            MATRIX3 squash;
            SPARK_ConeEmitter emitter;
            VEC3 target;
            MATRIX43 *basis;

            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xE5AB3D7B, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            Unlink(&state->link);
            self->mode = 2;
            self->timer = 0.0f;
            if (self->object != 0) {
                SetAlpha(self->object, 1.0f);
            }
            self->flags |= 0x40;
            self->color = 0xFFFFFFFF;
            MakeScale(&squash, 1.0f, 0.1f, 1.0f);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3((MATRIX4 *)self, (MATRIX4 *)self, &squash);
            self->pos.y -= 0.8f;
            emitter.field_34 = 0.0f;
            emitter.field_30 = 0.0f;
            emitter.field_38 = 0.3f;
            emitter.field_3C = self->pos.y;
            emitter.field_40 = D_L23_002448F8;
            Copy(&target, &KudzuEye_GetMoby__Fv()->pos);
            target.y += 18.0f;
            basis = &emitter.matrix;
            AimAt(basis, &self->pos, &target);
            BuildBasis43(basis, &G_UpVector);
            EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L23_0020CB84, &emitter, 0x28, 0.0f, 0.0f);
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(KudzuEye_GetMoby__Fv(), 0x611FBB6B, 0x95CBF2F7, &basis->y, &basis->pos, self);
            KudzuHelp_AlertLemonKilled__Fv();
        }
    } else if (self->mode == 2) {
        int alpha;

        if (Fade(&alpha, &self->timer, 0xFF, 0, 1.0f / (1.5f * 25.0f))) {
            KudzuEye_ReleaseLemonTrigger__FP7Trigger(state->trigger);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else if (self->object != 0) {
            SetAlpha(self->object, (float)alpha / 255.0f);
        }
    }
}
