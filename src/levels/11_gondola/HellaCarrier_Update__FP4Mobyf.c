/* HellaCarrier_Update__FP4Mobyf -- 1068 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the carrier along its curve, puts it back into the dynamic grid that
 * fits its size and plays the animation for flying forward, backward or
 * sideways. It halts at curve points with a stop and goes on when the timer
 * has run out. Mode 0 has its own, empty case.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                         /* 0x0F */
    const Moby *owner;                          /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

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

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    void *stop;                     /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;
    CurvePoint *points;             /* 0x04 */
} Curve;

typedef struct HellaCarrierParams {
    Curve *curve;                   /* 0x00 */
} HellaCarrierParams;

typedef struct HellaCarrierState {
    WorldGridTransientLink link;    /* 0x00 */
    char pad_18[0x78];
    unsigned char point;            /* 0x90 */
} HellaCarrierState;

struct Moby {
    VEC3 left;                      /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    HellaCarrierParams *params;     /* 0x54 */
    HellaCarrierState *state;       /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
};

extern const float D_L11_003C61FC;
extern WorldGrid G_dynaGrid[];

extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const Curve *curve,
                                                     unsigned char *point, float speed, int a,
                                                     VEC3 *direction, float *rest, int b);
extern void HellaCarrier_ChangeState__FP4MobyUi(Moby *self, unsigned int mode);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubFlat(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void Unlink(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ void Relink(WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
                              unsigned int attributes, int grid)
{
    Unlink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ unsigned int GetGridAttributes(const Moby *self)
{
    MobyForm *form = &self->type->forms[self->form];
    unsigned int base = self->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;

    if (form->unk_0C == 0)
        attributes = plain;
    if (form->unk_10 != 0)
        attributes |= 0x100;
    if (form->unk_14 != 0)
        attributes |= 0x200;
    if (self->type->unk_4B == 1)
        attributes |= 0x800;
    if ((self->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
}

static __inline__ void UpdateGrid(Moby *self, WorldGridTransientLink *link)
{
    unsigned int attributes = GetGridAttributes(self) | 0x10;
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        Relink(link, &min, &max, attributes, IsLarge(&min, &max));
    else
        Unlink(link);
}

static __inline__ unsigned char Normalize(VEC2 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y;
    float inv;

    if (lengthSq < 9.5367431640625e-07f)
        return 0;
    inv = 1.0f / sqrtf(lengthSq);
    v->x = inv * v->x;
    v->y = inv * v->y;
    return 1;
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ Bool8 IsNear(float a, float b)
{
    Bool8 near;

    near.value = __builtin_fabsf(a - b) <= D_L11_003C61FC;
    return near;
}

void HellaCarrier_Update__FP4Mobyf(Moby *self, float dt)
{
    HellaCarrierParams *params = self->params;
    HellaCarrierState *state = self->state;

    switch (self->mode) {
    case 0:
        break;
    case 1: {
        VEC3 previous;
        unsigned char point = state->point;

        Copy(&previous, &self->pos);
        if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&self->pos, params->curve, &state->point,
                                                      0.5f, 1, 0, 0, 1)) {
            HellaCarrier_ChangeState__FP4MobyUi(self, 0);
            return;
        }
        UpdateGrid(self, &state->link);
        if (point != state->point && params->curve->points[state->point].stop != 0) {
            HellaCarrier_ChangeState__FP4MobyUi(self, 2);
            return;
        }
        {
            VEC2 direction;

            SubFlat(&direction, &previous, &self->pos);
            if (Normalize(&direction)) {
                float along = direction.x * self->left.x + direction.y * self->left.z;
                int anim = MOBY_GetMobyAnim__FPC4Moby(self);

                if (IsNear(along, 1.0f).value) {
                    if (anim != 1)
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
                } else if (IsNear(along, -1.0f).value) {
                    if (anim != 2)
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
                } else if (anim != 0) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
                }
            }
        }
        break;
    }
    case 2:
        self->timer -= dt;
        if (self->timer <= 0.0f)
            HellaCarrier_ChangeState__FP4MobyUi(self, 1);
        break;
    }
}
