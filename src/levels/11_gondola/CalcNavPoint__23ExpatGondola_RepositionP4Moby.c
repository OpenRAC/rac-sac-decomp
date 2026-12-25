/* CalcNavPoint__23ExpatGondola_RepositionP4Moby -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the next point to move to: three units towards a target that is more than nine
 * units away, else five units to one side and slightly ahead. The side alternates.
 *
 * In the sideways case the x, y and z of the point are stored before the step ahead is
 * added, and stored again afterwards.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    char pad_0C[0x14];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct ExpatGondola_Reposition {
    char pad_00[0xC];
    unsigned char side;             /* 0x0C */
} ExpatGondola_Reposition;

extern float sqrtf(float x);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern void ExpatGondola_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);

static __inline__ float Distance2DSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void CalcNavPoint__23ExpatGondola_RepositionP4Moby(ExpatGondola_Reposition *self, Moby *moby)
{
    VEC3 target;
    VEC4 point;
    VEC3 dir;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    if (Distance2DSq(&target, &moby->pos) > 81.0f) {
        Subtract(&dir, &target, &moby->pos);
        Normalize(&dir);
        AddScaled((VEC3 *)&point, &moby->pos, &dir, 3.0f);
    } else {
        if (self->side)
            Set(&dir, moby->right.x, moby->right.y, moby->right.z);
        else
            Set(&dir, -moby->right.x, -moby->right.y, -moby->right.z);
        AddScaled((VEC3 *)&point, &moby->pos, &dir, 5.0f);
        AddScaled((VEC3 *)&point, (VEC3 *)&point, &moby->forward, 0.5f);
    }
    point.w = 1.0f;
    ExpatGondola_SetNavPoint__FP4MobyP4VEC4(moby, &point);
    self->side ^= 1;
}
