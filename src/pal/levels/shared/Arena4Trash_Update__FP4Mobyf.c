/* Arena4Trash_Update__FP4Mobyf -- 868 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fades a piece of trash out at the end of its life, moves and turns it with the ball
 * physics, and draws it level towards the vertical axis through the origin. Close to that
 * axis it is turned round it and sinks instead. The crown is not drawn in.
 * The surface information that the simulation fills in is not read, and the turn writes
 * the height back unchanged.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct BALLPHYSICS_Dispatcher {
    char pad_00[0x2C];
    unsigned short slots[1];        /* 0x2C */
} BALLPHYSICS_Dispatcher;

typedef struct BALLPHYSICS_Config {
    float unk_00;                   /* 0x00 */
    float spinDamping;              /* 0x04 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;            /* 0x00 */
    char pad_01[0xF];
    VEC3 axis;                      /* 0x10 */
    float sine;                     /* 0x1C */
    float cosine;                   /* 0x20 */
} BALLPHYSICS_Body;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    void *state;                    /* 0x58 */
    char pad_5C[0xC];
    unsigned int color;             /* 0x68 */
    char pad_6C[4];
    float timer;                    /* 0x70 */
} Moby;

extern BALLPHYSICS_Dispatcher g_a4Trash_physics;
extern const BALLPHYSICS_Config D_L03_00294A10;

extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int fptoui(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);
extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out, const MATRIX3 *m, int op,
                                                                       float x, float y, float z, float s, float c);
extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos, CollSurfaceInfo *surface,
    const BALLPHYSICS_Config *config, float a, float b);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The level direction from a point to the vertical axis through the origin. */
static __inline__ void SetInward(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = 0.0f;
    out->z = -a->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* Turns a point around the vertical axis. */
static __inline__ void RotateY(VEC3 *v, float angle)
{
    float c = cosf(angle);
    float s = SineFromCosine(angle, c);

    Set(v, v->x * c + v->z * s, v->y, v->z * c - v->x * s);
}

/* Slows the spin of a body by moving its rotation towards none. */
static __inline__ void DampSpin(BALLPHYSICS_Body *body, const BALLPHYSICS_Config *config)
{
    float c = body->cosine * config->spinDamping + (1.0f - config->spinDamping);
    float s = body->sine * config->spinDamping;
    float scale;

    scale = 1.0f / sqrtf(c * c + s * s);
    body->cosine = c * scale;
    body->sine = s * scale;
}

/* Moves a body that flies, and only slows the spin of one that rests. */
static __inline__ void UpdateBody(BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos,
                                  const BALLPHYSICS_Config *config)
{
    if (body->flags & 4) {
        DampSpin(body, config);
    } else {
        CollSurfaceInfo surface;

        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, pos, &surface, config, 0.06f, 250.0f);
    }
}

static __inline__ void RotateAroundAxis(MATRIX3 *matrix, const VEC3 *axis, float sine, float cosine)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(matrix, matrix, 0, axis->x, axis->y, axis->z, sine,
                                                                cosine);
}

void Arena4Trash_Update__FP4Mobyf(Moby *self, float dt)
{
    BALLPHYSICS_Body *body = self->state;

    self->timer -= 1.0f;
    if (self->timer < 0.0f)
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    if (self->timer < 125.0f)
        self->color = (fptoui(self->timer / 125.0f * 255.0f) << 24) | 0xFFFFFF;

    UpdateBody(body, &g_a4Trash_physics, &self->matrix.pos, &D_L03_00294A10);
    {
        MATRIX3 matrix;

        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&matrix, &self->matrix);
        RotateAroundAxis(&matrix, &body->axis, body->sine, body->cosine);
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &matrix);
    }

    if (self->type->forms[self->form].id != 0xA72D7F54) {
        VEC3 inward;
        float distance;

        SetInward(&inward, &self->matrix.pos);
        distance = Length(&inward);
        Scale(&inward, 1.0f / distance);
        if (distance > 0.25f) {
            AddScaled(&self->matrix.pos, &inward, 6.0f * (1.0f / 50.0f));
        } else {
            RotateY(&self->matrix.pos, 0.0174532924f);
            self->matrix.pos.y -= 0.01f;
        }
    }
}
