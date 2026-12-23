/* MOBY_GetCollisionAABB__FP4VEC3T0PC4MobyPC7MATRIX4 -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the bounds of the two collision meshes and of the collision box
 * of the moby's current form, and merges them into one world-space box.
 * Returns 0 when the form has no collision.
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

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct CollisionMesh {
    unsigned char count;        /* 0x00 */
    char pad_01[3];
    void *data;                 /* 0x04 */
} CollisionMesh;

typedef struct CollisionBox {
    char pad_00[0x38];
    VEC3 min;                   /* 0x38 */
    VEC3 max;                   /* 0x44 */
} CollisionBox;

typedef struct MobyForm {
    char pad_00[0xC];
    CollisionMesh *meshA;       /* 0x0C */
    CollisionMesh *meshB;       /* 0x10 */
    CollisionBox *box;          /* 0x14 */
    char pad_18[0x34 - 0x18];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
} Moby;

extern void func_L01_05F018(VEC3 *min, VEC3 *max, void *data, int count, const MATRIX4 *matrix);
extern void GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(VEC3 *min, VEC3 *max, const VEC3 *center,
    const VEC3 *half, const VEC3 *right, const VEC3 *up, const VEC3 *forward);
extern void MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(VEC3 *min, VEC3 *max, const VEC3 *minA,
    const VEC3 *maxA, const VEC3 *minB, const VEC3 *maxB);

static __inline__ void Vec3Middle(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x;
    float y;
    float z;

    x = (a->x + b->x) * 0.5f;
    y = (a->y + b->y) * 0.5f;
    z = (a->z + b->z) * 0.5f;
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void CollisionBoxGetAABB(VEC3 *min, VEC3 *max, const CollisionBox *box,
    const MATRIX4 *matrix)
{
    VEC3 center;
    VEC3 half;

    Vec3Middle(&center, &box->min, &box->max);
    Vec3Sub(&half, &center, &box->min);
    GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(min, max, &center, &half,
        (const VEC3 *)&matrix->row[0], (const VEC3 *)&matrix->row[1],
        (const VEC3 *)&matrix->row[2]);
    Vec3Add(min, (const VEC3 *)&matrix->row[3]);
    Vec3Add(max, (const VEC3 *)&matrix->row[3]);
}

int MOBY_GetCollisionAABB__FP4VEC3T0PC4MobyPC7MATRIX4(VEC3 *min, VEC3 *max, const Moby *moby,
    const MATRIX4 *matrix)
{
    VEC3 mins[4];
    VEC3 maxs[4];
    MobyForm *form;
    CollisionMesh *meshA;
    CollisionMesh *meshB;
    CollisionBox *box;
    int count;
    int i;

    if (moby->type == 0)
        return 0;
    form = &moby->type->forms[moby->form];
    if (form != 0) {
        count = 0;
        meshA = form->meshA;
        meshB = form->meshB;
        box = form->box;
        if (meshA != 0 && meshA->count != 0) {
            func_L01_05F018(&mins[count], &maxs[count], meshA->data, meshA->count, matrix);
            count++;
        }
        if (meshB != 0 && meshB->count != 0) {
            func_L01_05F018(&mins[count], &maxs[count], meshB->data, meshB->count, matrix);
            count++;
        }
        if (box != 0) {
            CollisionBoxGetAABB(&mins[count], &maxs[count], box, matrix);
            count++;
        }
        if (count != 0) {
            Vec3Copy(min, &mins[0]);
            Vec3Copy(max, &maxs[0]);
            for (i = 1; i != count; i++)
                MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(min, max, min, max, &mins[i], &maxs[i]);
            return 1;
        }
    }
    return 0;
}
