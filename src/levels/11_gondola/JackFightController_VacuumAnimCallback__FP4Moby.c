/* JackFightController_VacuumAnimCallback__FP4Moby -- 868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Covers the bones of the vacuum with appear puffs, adds a trail behind its last
 * bone, then calls and restores the animation callback the weapon had before.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MATRIX4 { VEC3 right; float rw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

struct Moby;
typedef void (*AnimCallback)(struct Moby *moby);

typedef struct MobyAnim {
    char pad_00[0xB0];
    AnimCallback callback;      /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x08];
    MobyAnim *anim;             /* 0x48 */
} Moby;

/* The callback the weapon had before. */
typedef struct SavedCallback { AnimCallback call; } SavedCallback;
extern SavedCallback D_L11_00284E3C;

extern float sqrtf(float x);
extern unsigned int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int world);
extern MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int world);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int scaled, int t);
extern void JackFightController_SpawnParticles__FPC4VEC3T0i(const VEC3 *start, const VEC3 *line, int count);

static __inline__ float LengthSq(const VEC3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }
static __inline__ float Length(const VEC3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }
static __inline__ void Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float scale = length / Length(v);

    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v) { out->x = -v->x; out->y = -v->y; out->z = -v->z; }

void JackFightController_VacuumAnimCallback__FP4Moby(Moby *moby)
{
    VEC3 start, end, line;
    MATRIX4 tip;
    float density = Length(&moby->matrix.at) * 5.0f;
    float spacing = 1.0f / density;
    float minLength = spacing * spacing;
    unsigned int count = ANIM_GetBoneCount__FPC4Moby(moby);
    unsigned int bone;

    for (bone = 1; bone < count; bone++) {
        const MATRIX4 *parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, bone, 0);
        const MATRIX4 *matrix = ANIM_GetBoneMatrix__FPC4MobyUib(moby, bone, 0);
        float length;
        float lengthSq = DistanceSq(&parent->pos, &matrix->pos);

        if (!(lengthSq < minLength * minLength) && !(LengthSq(&matrix->at) < 0.00001f)) {
            Copy(&start, &parent->pos);
            Copy(&end, &matrix->pos);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&start, &moby->matrix, &start);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&end, &moby->matrix, &end);
            line.x = end.x - start.x;
            line.y = end.y - start.y;
            line.z = end.z - start.z;
            length = sqrtf(lengthSq);
            JackFightController_SpawnParticles__FPC4VEC3T0i(&start, &line, (int)(density * length));
        }
    }
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &tip, count - 1, 1, 0);
    SetLength(&start, &moby->matrix.up, 1.5f);
    Negate(&start, &start);
    JackFightController_SpawnParticles__FPC4VEC3T0i(&tip.pos, &start, 20);
    D_L11_00284E3C.call(moby);
    moby->anim->callback = D_L11_00284E3C.call;
}
