/* MOBY_GetCollisionAABBLocalUpRotating__FP4VEC3T0PC4Moby -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Merges the bounds that both sphere sets and the collision mesh of the moby's
 * form can sweep while the moby turns about its up axis, then scales them by the length
 * of the first matrix row. Returns 0 when there is nothing to bound.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SphereSet {
    unsigned char count; /* 0x00 */
    void *spheres;       /* 0x04 */
} SphereSet;

typedef struct CollisionMesh {
    char pad_00[0x38];
    VEC3 min;            /* 0x38 */
    VEC3 max;            /* 0x44 */
} CollisionMesh;

typedef struct MobyForm {
    char pad_00[0xC];
    SphereSet *spheresA; /* 0x0C */
    SphereSet *spheresB; /* 0x10 */
    CollisionMesh *mesh; /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;    /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC3 right;         /* 0x00 */
    char pad_0C[0x34];
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
} Moby;

extern void func_L01_05EA88(VEC3 *min, VEC3 *max, void *spheres, int count);
extern void func_L01_05E890(VEC3 *min, VEC3 *max, const VEC3 *boxMin, const VEC3 *boxMax);
extern void MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(VEC3 *min, VEC3 *max, const VEC3 *minA, const VEC3 *maxA, const VEC3 *minB, const VEC3 *maxB);
extern float sqrtf(float x);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

int MOBY_GetCollisionAABBLocalUpRotating__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby)
{
    VEC3 mins[3];
    VEC3 maxs[3];
    MobyForm *form;
    SphereSet *spheresA;
    SphereSet *spheresB;
    CollisionMesh *mesh;
    int count;
    int i;
    float scale;

    if (moby->type == 0) {
        return 0;
    }
    form = &moby->type->forms[moby->form];
    if (form != 0) {
        spheresA = form->spheresA;
        spheresB = form->spheresB;
        mesh = form->mesh;
        count = 0;
        if (spheresA != 0 && spheresA->count != 0) {
            func_L01_05EA88(&mins[count], &maxs[count], spheresA->spheres, spheresA->count);
            count++;
        }
        if (spheresB != 0 && spheresB->count != 0) {
            func_L01_05EA88(&mins[count], &maxs[count], spheresB->spheres, spheresB->count);
            count++;
        }
        if (mesh != 0) {
            func_L01_05E890(&mins[count], &maxs[count], &mesh->min, &mesh->max);
            count++;
        }
        if (count != 0) {
            Copy(min, &mins[0]);
            Copy(max, &maxs[0]);
            for (i = 1; i != count; i++) {
                MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(min, max, min, max, &mins[i], &maxs[i]);
            }
            scale = Length(&moby->right);
            Scale(min, min, scale);
            Scale(max, max, scale);
            return 1;
        }
    }
    return 0;
}
