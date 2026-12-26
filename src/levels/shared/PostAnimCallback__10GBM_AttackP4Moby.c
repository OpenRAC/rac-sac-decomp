/* PostAnimCallback__10GBM_AttackP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the effect of the attack of a gadget bot: the right side of the bot becomes the
 * front of the matrix and the front, turned around, its right side; the matrix moves to
 * a bone of the bot and the center of the effect lies one step in front of that.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right, up, forward, pos;
} MATRIX4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} Moby;

typedef struct AttackData {
    char pad_00[0x1C];
    MATRIX4 matrix;                         /* 0x1C */
    char pad_5C[0x60];
    VEC3 center;                            /* 0xBC */
} AttackData;

typedef struct StateMachine {
    char pad_00[0x0C];
    AttackData *data;                       /* 0x0C */
} StateMachine;

typedef struct GBM_Attack {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} GBM_Attack;

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC4 *pos, unsigned int bone, int a, int b);

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Add(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    float x, y, z;

    x = b->x;
    out->x = a->x + x;
    y = b->y;
    out->y = a->y + y;
    z = b->z;
    out->z = a->z + z;
}

void PostAnimCallback__10GBM_AttackP4Moby(GBM_Attack *self, Moby *moby)
{
    AttackData *data = self->machine->data;

    Copy(&data->matrix.forward, &moby->right);
    Negate(&data->matrix.right, &moby->forward);
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &data->matrix.pos, 32, 1, 0);
    Add(&data->center, &data->matrix.pos, &moby->forward);
}
