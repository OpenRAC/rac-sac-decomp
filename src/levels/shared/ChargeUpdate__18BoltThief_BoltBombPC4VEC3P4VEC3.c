/* ChargeUpdate__18BoltThief_BoltBombPC4VEC3P4VEC3 -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update for the charging bolt bomb: advances its charge and spin,
 * draws the rotated glow card at the bolt's bone and emits the charge sparks.
 */

typedef struct BBVec3 {
    float x;
    float y;
    float z;
} BBVec3;

typedef struct BBMatrix4 {
    float m[16];
} BBMatrix4;

struct Moby;

typedef struct BBRef {
    char pad_00[0x10];
    struct Moby *moby;               /* +0x10 */
} BBRef;

typedef struct BBBolt {
    char pad_00[4];
    BBRef *ref;                      /* +0x04 */
    char pad_08[0x18 - 0x08];
    float charge;                    /* +0x18 */
    float phase;                     /* +0x1C */
} BBBolt;

typedef struct BBEmit {
    BBVec3 pos;                      /* +0x00 */
    float radius;                    /* +0x0C */
    float scale;                     /* +0x10 */
    void *tex;                       /* +0x14 */
} BBEmit;

typedef struct BBTexture {
    unsigned int handle;
} BBTexture;

extern BBVec3 D_L16_002B7938;
extern int D_L16_00275DC8;
extern char D_L16_00275DD0[];
extern BBTexture g_boltThief_hatchGlow;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(struct Moby *, BBMatrix4 *, unsigned int, int, unsigned int);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(BBVec3 *, BBMatrix4 *, BBVec3 *);
extern float floorf(float);
extern void DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(BBVec3 *, BBVec3 *, unsigned int, float, float, unsigned int, float);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int, BBEmit *, int, float, float);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void CopyVec3(BBVec3 *out, const BBVec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

void ChargeUpdate__18BoltThief_BoltBombPC4VEC3P4VEC3(BBBolt *self, const BBVec3 *from, BBVec3 *to)
{
    BBMatrix4 mtx;
    BBVec3 pos;
    BBEmit emit;
    float limit;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self->ref->moby, &mtx, 0x15, 1, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &mtx, &D_L16_002B7938);

    limit = 0.25f;
    self->phase += 0.03f;
    self->phase = *Min(&self->phase, &limit);

    self->charge += 0.8f;
    self->charge = WrapAngle(self->charge);

    DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&pos, (BBVec3 *)&mtx,
        g_boltThief_hatchGlow.handle, self->phase, self->phase, 0xFFFFFFFF, self->charge);

    CopyVec3(&emit.pos, &pos);
    emit.radius = 1.0f;
    emit.scale = 1.5f;
    emit.tex = D_L16_00275DD0;
    EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L16_00275DC8, &emit, 12, 0.0f, 0.0f);
}
