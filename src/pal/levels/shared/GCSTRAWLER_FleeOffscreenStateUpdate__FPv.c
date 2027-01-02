/* GCSTRAWLER_FleeOffscreenStateUpdate__FPv -- 756 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a trawler that flees off the screen: turns it toward a point that
 * moves away, speeds it up, updates its matrices and ends the state on time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10F728.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct {
    char pad_00[0x18];
    float maxSpeed;     /* 0x18 */
    float acceleration; /* 0x1C */
    char pad_20[0xC];
    float aimSpeed;     /* 0x2C */
    char pad_30[4];
    float wakeRatio;    /* 0x34 */
} TrawlerConfig;

typedef struct {
    char pad_000[8];
    unsigned char done;       /* 0x008 */
    char pad_009;
    unsigned char flags;      /* 0x00A */
    char pad_00B;
    VEC3 direction;           /* 0x00C */
    float distance;           /* 0x018 */
    float speed;              /* 0x01C */
    float timer;              /* 0x020 */
    char pad_024[0x88];
    MATRIX43 frame;           /* 0x0AC */
    MATRIX43 local;           /* 0x0DC */
    MATRIX43 world;           /* 0x10C */
    MATRIX43 model;           /* 0x13C */
    char pad_16C[0x128];
    VEC3 heading;             /* 0x294 */
    float scale;              /* 0x2A0 */
    char pad_2A4[4];
    int active;               /* 0x2A8 */
    float turn;               /* 0x2AC */
    char pad_2B0[0x94];
    TrawlerConfig *config;    /* 0x344 */
    char pad_348[0x130];
    float wakeLength;         /* 0x478 */
} Trawler;

extern MATRIX43 D_L24_003A30A8;
extern char D_L24_003A5060[];
extern VEC3 D_L24_0025C208;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *current, float *state, const VEC3 *target, float step, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *reference, const VEC3 *fallback);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *m, float x, float y, float z);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float length;
    float inverse;

    length = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(length);
    inverse = 1.0f / length;
    out->x = inverse * v->x;
    out->y = inverse * v->y;
    out->z = inverse * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Completes a frame from its forward and up vectors. */
static __inline__ void SetAxes(MATRIX43 *frame, const VEC3 *forward, const VEC3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&frame->row[0], &frame->row[1], forward, up, &frame->row[0]);
    Copy(&frame->row[2], forward);
}

static __inline__ void Translate(MATRIX43 *out, const MATRIX43 *m, const VEC3 *offset)
{
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(out, 0, m, offset->x, offset->y, offset->z);
}

static __inline__ void ScaleAll(MATRIX43 *m, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, m, scale, scale, scale);
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

/* Aims the heading at a point that moves away in the space of the view. */
static __inline__ void Aim(Trawler *self, VEC3 *heading, const MATRIX43 *view)
{
    VEC3 offset;
    VEC3 target;
    VEC3 direction;

    self->distance += self->config->aimSpeed;
    Scale(&offset, self->distance, &self->direction);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&target, view, &offset);
    Sub(&direction, &target, &self->world.row[3]);
    Normalize(heading, &direction);
}

void GCSTRAWLER_FleeOffscreenStateUpdate__FPv(void *object)
{
    Trawler *self = object;
    MATRIX43 *view = &D_L24_003A30A8;
    TrawlerConfig *config = self->config;
    float scale;

    Aim(self, &self->heading, view);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->frame.row[2], &self->turn, &self->heading, 5.0f * (1.0f / 25.0f), 0.8464816808700562f);
    SetAxes(&self->frame, &self->frame.row[2], &view->row[1]);
    self->speed = Min(self->speed + config->acceleration, config->maxSpeed);
    AddScaled(&self->frame.row[3], &self->frame.row[3], &self->frame.row[2], self->speed);
    self->wakeLength = self->speed * config->wakeRatio * 0.5f;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&self->world, &self->local, &self->frame);
    ScaleAll(&self->world, self->scale);
    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A5060, 0);
    Translate(&self->model, &self->world, &D_L24_0025C208);
    ScaleAll(&self->model, scale);
    self->timer -= 1.0f;
    if (!(self->flags & 2) || self->timer < 0.0f) {
        self->active = 0;
        self->done = 1;
    }
}
