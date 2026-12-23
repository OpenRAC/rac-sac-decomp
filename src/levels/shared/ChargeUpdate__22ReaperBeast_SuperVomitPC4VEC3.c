/* ChargeUpdate__22ReaperBeast_SuperVomitPC4VEC3 -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the charge-up streaks in front of the reaper beast's mouth while it
 * prepares its big vomit attack.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ReaperBeast_SuperVomit {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} ReaperBeast_SuperVomit;

typedef struct STREAK_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0, radius1;         /* 0x0C */
    const void *config;             /* 0x14 */
} STREAK_SphereEmitter;

extern const VEC3 D_L03_002D5628;
extern STREAK_SphereEmitter D_L03_00294FB0;
extern int D_L03_00294F78;
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int flag, int t);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter, int count, float a, float b);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/* A point given along the forward, up and side axes of a matrix, in the world. */
static __inline__ void OffsetPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *offset)
{
    float x = m->row[3].x + m->row[2].x * offset->x;
    float y = m->row[3].y + m->row[2].y * offset->x;
    float z = m->row[3].z + m->row[2].z * offset->x;
    x += m->row[1].x * offset->y;
    y += m->row[1].y * offset->y;
    z += m->row[1].z * offset->y;
    x += m->row[0].x * offset->z;
    y += m->row[0].y * offset->z;
    z += m->row[0].z * offset->z;

    Set(out, x, y, z);
}

void ChargeUpdate__22ReaperBeast_SuperVomitPC4VEC3(ReaperBeast_SuperVomit *self, const VEC3 *target)
{
    MATRIX4 mouth;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self->machine->moby, &mouth, 7, 1, 0);
    OffsetPoint(&D_L03_00294FB0.center, &mouth, &D_L03_002D5628);
    EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L03_00294F78, &D_L03_00294FB0, 5, 0.0f, 0.0f);
}
