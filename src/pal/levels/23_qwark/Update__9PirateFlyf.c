/* Update__9PirateFlyf -- 588 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spins the flying pirate around its centre and moves it along, until its time
 * runs out or it hits the world and explodes.
 *
 * The position at the start of the frame is copied to a local that is never read, as in
 * the original code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PAR_Group {
    char pad_00[0x24];
    int count; /* 0x24 */
} PAR_Group;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    VEC3 right; /* 0x00 */
    char pad_0C[4];
    VEC3 up; /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct PirateFlyContext {
    PAR_Group explosion;    /* 0x00 */
    VEC3 velocity;          /* 0x28 */
    float time;             /* 0x34 */
    float spin;             /* 0x38 */
    unsigned char exploded; /* 0x3C */
} PirateFlyContext;

typedef struct StateMachine {
    char pad_00[0xC];
    PirateFlyContext *context; /* 0x0C */
    Moby *moby;                /* 0x10 */
} StateMachine;

typedef struct PirateFly {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} PirateFly;

typedef struct CollSurfaceInfo {
    int unk_00[8];
} CollSurfaceInfo;

extern const VEC3 g_zeroVec3;
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(MATRIX4 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(void *out, const void *a, const void *b);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *a, VEC3 *b, VEC3 *c, VEC3 *d, float *depth, CollSurfaceInfo *surface, const VEC3 *centre, float radius,
    int e, int f, int g, unsigned int h, int i);
extern void PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(Moby *moby, void *group);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Update__9PirateFlyf(PirateFly *self, float dt)
{
    PirateFlyContext *context = self->machine->context;
    Moby *moby = self->machine->moby;

    if (context->exploded) {
        if (context->explosion.count <= 0) {
            PAR_DestroyGroup__FP9PAR_Group(&context->explosion);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    } else {
        VEC3 centre;
        VEC3 start;
        MATRIX4 rotation;
        VEC3 hitPos;
        VEC3 hitNormal;
        VEC3 hitA;
        VEC3 hitB;
        CollSurfaceInfo surface;
        float depth;

        Add(&centre, &moby->pos, &moby->up);
        context->spin *= 0.95f;
        Copy(&start, &moby->pos);
        AddScaled(&moby->pos, &g_zeroVec3, &moby->up, -1.0f);
        VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(&rotation, &moby->right, context->spin);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(moby, moby, &rotation);
        Add(&moby->pos, &moby->pos, &centre);
        Add(&moby->pos, &moby->pos, &context->velocity);
        context->time -= 1.0f / 25.0f;
        if (context->time <= 0.0f
            || (unsigned char)MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
                   &hitPos, &hitNormal, &hitA, &hitB, &depth, &surface, &centre, 0.5f, 0x828, 0, 0, 0, 1)) {
            PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(moby, &context->explosion);
            moby->flags |= 0x28;
            context->exploded = 1;
        }
    }
}
