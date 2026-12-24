/* PostAnimCallback__12WalloperBurnP4Moby -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point between a random bone of the burning object and the
 * parent of that bone, and emits dust there from two emitters, two particles
 * per update each.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[3]; VEC4 pos; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct DUST_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
} DUST_SphereEmitter;

typedef struct WalloperBurn {
    char pad_00[0x10];
    float smokeTime;                        /* 0x10 */
    float fireTime;                         /* 0x14 */
} WalloperBurn;

extern int D_L03_002976FC;
extern DUST_SphereEmitter D_L03_00297700;
extern int D_L03_00297720;
extern DUST_SphereEmitter D_L03_00297728;

extern int rand(void);
extern float floorf(float x);
extern int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern const MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern const MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void SetCenter(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Emits the whole particles due at `rate` per update when there are more than
 * `minimum`, and keeps the fraction left in `start`. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *start, float rate)
{
    float minimum = 0.0f;
    float step = 1.0f / rate;
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

void PostAnimCallback__12WalloperBurnP4Moby(WalloperBurn *self, const Moby *moby)
{
    int bone = RandomBelow(ANIM_GetBoneCount__FPC4Moby(moby));
    const MATRIX4 *matrix = ANIM_GetBoneMatrix__FPC4MobyUib(moby, bone, 0);
    const MATRIX4 *parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, bone, 0);
    VEC4 pos;

    pos.w = 1.0f;
    Subtract(&pos, &matrix->pos, &parent->pos);
    Scale(&pos, &pos, rand() * 4.65661287e-10f);
    Add(&pos, &pos, &parent->pos);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, &moby->matrix, &pos);
    SetCenter(&D_L03_00297700.center, pos.x, pos.y, pos.z);
    SetCenter(&D_L03_00297728.center, pos.x, pos.y, pos.z);
    EmitDust(D_L03_002976FC, &D_L03_00297700, &self->smokeTime, 2.0f);
    EmitDust(D_L03_00297720, &D_L03_00297728, &self->fireTime, 2.0f);
}
