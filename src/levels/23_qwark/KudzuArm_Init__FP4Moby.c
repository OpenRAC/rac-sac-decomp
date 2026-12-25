/* KudzuArm_Init__FP4Moby -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby link of its parameters, adds the arm to the dynamic grid that
 * fits its size, installs the animation callbacks and keeps the length of its
 * forward axis and the inverse of it. Fails with 0 when the link cannot be resolved.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms; /* 0x04 */
    char pad_08[0x43];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct GridNode {
    unsigned short index; /* 0x00 */
    unsigned char kind; /* 0x02 */
    unsigned char grid; /* 0x03 */
    struct Moby *owner; /* 0x04 */
} GridNode;

typedef struct KudzuArmState {
    GridNode node; /* 0x00 */
    char pad_08[0xC];
    float length; /* 0x14 */
    float invLength; /* 0x18 */
} KudzuArmState;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby); /* 0xB0 */
    void (*modifyJoints)(struct Moby *moby); /* 0xB4 */
} MobyAnim;

typedef struct Moby {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    unsigned char mode; /* 0x45 */
    char pad_46[0x2];
    MobyAnim *anim; /* 0x48 */
    char pad_4C[0x8];
    struct MobyLink *params; /* 0x54 */
    KudzuArmState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridNode *node, const VEC4 *min, const VEC4 *max, unsigned int attributes);
extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void KudzuArm_PostAnimCallback__FP4Moby(Moby *moby);
extern void KudzuArm_ModifyJointsCallback__FP4Moby(Moby *moby);

static __inline__ int IsLarge(const VEC4 *min, const VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(GridNode *node, const VEC4 *min, const VEC4 *max, unsigned int attributes, int grid)
{
    node->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], node, min, max, attributes);
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

int KudzuArm_Init__FP4Moby(Moby *self)
{
    KudzuArmState *state = self->state;
    MobyForm *form;
    VEC4 min;
    VEC4 max;
    unsigned int attributes;
    unsigned int flags;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(self->params, 0)) {
        return 0;
    }
    state->node.kind = 2;
    state->node.index = 0xFFFF;
    state->node.owner = self;
    form = &self->type->forms[self->form];
    flags = self->flags & 0x1420;
    attributes = flags | 1;
    if (form->field_0C != 0) {
        attributes = flags | 0x81;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddToGrid(&state->node, &min, &max, attributes, IsLarge(&min, &max));
    }
    self->anim->postAnim = KudzuArm_PostAnimCallback__FP4Moby;
    self->anim->modifyJoints = KudzuArm_ModifyJointsCallback__FP4Moby;
    state->length = Length(&self->forward);
    state->invLength = 1.0f / state->length;
    self->flags |= 0x800000;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    self->mode = 0;
    return 1;
}
