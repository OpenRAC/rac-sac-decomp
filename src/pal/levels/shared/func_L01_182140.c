/* func_L01_182140 -- 1124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Builds the matrix of the held gadget: aims its local frame at the focus point, brings it into the
 * world, places the grip and pulls the gadget back with a damped spring when a wall is in the way.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    char pad_00[0x44];
    int hold; /* 0x44 */
} GadgetState;

typedef struct {
    char pad_000[0x574];
    GadgetState *gadgets; /* 0x574 */
} PLAYER;

typedef struct {
    char pad_000[0x578];
    MATRIX4 parent; /* 0x578 */
    MATRIX4 world;  /* 0x5B8 */
    char pad_5F8[0x710 - 0x5F8];
    VEC3 offset; /* 0x710 */
    char pad_71C[0x728 - 0x71C];
    float aimUp;      /* 0x728 */
    float aimForward; /* 0x72C */
    float aimSide;    /* 0x730 */
    float length;     /* 0x734 */
    float pull;       /* 0x738 */
    float pullSpeed;  /* 0x73C */
    float radius;     /* 0x740 */
    float focus;      /* 0x744 */
} Holder;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void VEC_MultiplyMatrix4x3__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float MOBYCOLL_CompressWandByWorld__FPC4VEC3T0ffii(const VEC3 *start, const VEC3 *dir, float length, float radius, int flags, int ignore);

#define ROW(m, i) ((VEC3 *)&(m)->row[i])

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void SubScaled(VEC3 *out, const VEC3 *b, float s)
{
    out->x -= b->x * s;
    out->y -= b->y * s;
    out->z -= b->z * s;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ float Normalize(VEC3 *out, const VEC3 *v)
{
    float length = Length(v);
    float inv = 1.0f / length;

    Scale(out, v, inv);
    return length;
}

/* Derives the other two axes of a matrix from its forward axis. */
static __inline__ void CompleteAxes(MATRIX4 *m)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(ROW(m, 0), ROW(m, 1), ROW(m, 2));
}

static __inline__ int IsHeldAs(GadgetState *gadget, int hold)
{
    return gadget->hold == hold;
}

static __inline__ void Spring(float *x, float *v, float goal)
{
    float d = *x - goal;
    float t = (*v + d * (15.0f * (1.0f / 25.0f))) * 0.606530666f;
    float n = t + d * 0.606530666f;

    *x = n + goal;
    *v = t - n * (15.0f * (1.0f / 25.0f));
}

void func_L01_182140(Holder *self, MATRIX4 *out, const VEC3 *grip)
{
    VEC3 eye;
    VEC3 focus;
    VEC3 aim;
    MATRIX4 local;
    VEC3 start;
    VEC3 end;
    VEC3 ray;
    VEC3 dir;
    float length;
    float cut;

    Set(&focus, 0.0f, 0.0f, self->focus);
    Set(&eye, self->offset.x - self->aimSide, self->offset.y + self->aimUp, self->offset.z - self->aimForward);
    Sub(&aim, &focus, &eye);
    Normalize(ROW(&local, 2), &aim);
    CompleteAxes(&local);
    Copy(ROW(&local, 3), &self->offset);
    VEC_MultiplyMatrix4x3__FP7MATRIX4PC7MATRIX4T1(&self->world, &local, &self->parent);

    if (IsHeldAs(g_pActivePlayer->gadgets, 0)) {
        Copy(ROW(out, 0), ROW(&self->world, 1));
        Negate(ROW(out, 1), ROW(&self->world, 2));
        Negate(ROW(out, 2), ROW(&self->world, 0));
    } else if (IsHeldAs(g_pActivePlayer->gadgets, 1)) {
        Copy(ROW(out, 2), ROW(&self->world, 1));
        Copy(ROW(out, 0), ROW(&self->world, 2));
        Copy(ROW(out, 1), ROW(&self->world, 0));
    }
    Copy(ROW(out, 3), ROW(&self->world, 3));
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(ROW(out, 3), out, grip);

    Copy(&start, ROW(&self->world, 3));
    AddScaled(&end, ROW(out, 3), ROW(&self->world, 2), self->length);
    Sub(&ray, &end, &start);
    length = Normalize(&dir, &ray);
    cut = MOBYCOLL_CompressWandByWorld__FPC4VEC3T0ffii(&start, &dir, length, self->radius, 0x60, 0);
    if (cut < 0.0f) {
        cut = 0.0f;
    }
    Spring(&self->pull, &self->pullSpeed, Dot(&ray, ROW(&self->world, 2)) - Dot(&dir, ROW(&self->world, 2)) * cut);
    SubScaled(ROW(out, 3), ROW(&self->world, 2), self->pull);
}
