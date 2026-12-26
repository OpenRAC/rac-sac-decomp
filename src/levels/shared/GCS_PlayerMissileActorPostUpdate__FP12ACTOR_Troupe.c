/* GCS_PlayerMissileActorPostUpdate__FP12ACTOR_Troupe -- 1656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the player's missiles: each spins around its course, is pulled toward
 * the nearest target and redraws its trail. A missile that hits something or
 * runs out of time bursts, damages what is near and is removed.
 * A removed missile is replaced by the last one unless it is the last itself;
 * the loop then repeats that same test, as the retail code does.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_120AA8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float cosine;
    float sine;
} Ring;

typedef struct Effect Effect;

typedef struct {
    VEC3 right;
    VEC3 up;
    VEC3 direction;
    VEC3 origin;
    VEC3 start;
    float age;
    VEC3 target;
    VEC3 end;
    Effect *trail;
    float cosine;
    float sine;
    float radius;
    Ring rings[2];
    void *object;
} Particle;

typedef struct ParticlePool {
    struct ParticlePool *next;
    char pad04[8];
    Particle *particles;
    int count;
} ParticlePool;

typedef struct {
    char pad00[4];
    float travel;
    float pull;
    char pad0C[0xC];
    float seek_range;
    char pad1C[4];
    float blast_range;
    char pad24[0x28];
    int trail;
    int burst;
    char hit[4];
} Settings;

typedef struct {
    char pad00[8];
    ParticlePool *pools;
    char pad0C[0x18];
    Settings *settings;
    float step;
    char pad2C[4];
    float length;
    char pad34[4];
    float hit_radius;
} ACTOR_Troupe;

typedef struct {
    VEC3 pos;
    char pad0C[4];
    unsigned int flags;
    char pad14[4];
} Target;

extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *up, const VEC3 *direction, const VEC3 *oldUp, const VEC3 *oldRight);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern Effect *GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(unsigned int id, const VEC3 *from, const VEC3 *to, const void *axes, Effect *effect);
extern void GCS_PlayerMissileDestroy__FP22GCS_PlayerMissileActor(Particle *p);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, void *sound, unsigned char loop, unsigned char force);
extern Target *GCSWORLD_FindNearestInCircle__FPC4VEC3fii(const VEC3 *pos, float range, int mask, int want);
extern void *GCSWORLD_CollideSphere__FPfP4VEC3T1PC4VEC3fii(float *range, VEC3 *point, VEC3 *normal, const VEC3 *center, float radius, int filter, int flags);
extern void GCSWORLD_DamageInSphere__FPC4VEC3fPC11GCS_HitInfoii(const VEC3 *point, float range, const void *hit, int filter, int flags);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void GCS_PlayerMissileActorPostUpdate__FP12ACTOR_Troupe(ACTOR_Troupe *emitter)
{
    Settings *settings = emitter->settings;
    float step = emitter->step;
    float length = emitter->length;
    float pull = settings->pull;
    float travel = settings->travel;
    float hitRadius = emitter->hit_radius;
    float seekRange = settings->seek_range;
    int trail = settings->trail;
    int burst = settings->burst;
    ParticlePool *pool;

    for (pool = emitter->pools; pool != 0; pool = pool->next) {
        Particle *p = pool->particles;
        Particle *end = p + pool->count;

        do {
            if (!(p->age < 0.0f)) {
                float sine = p->sine;
                float cosine = p->cosine;
                float oldX = p->right.x;
                float oldY = p->right.y;
                float oldZ = p->right.z;
                float oldUpX = p->up.x;
                float oldUpY = p->up.y;
                float oldUpZ = p->up.z;
                float rightX = cosine * oldX + sine * oldUpX;
                float rightY = cosine * oldY + sine * oldUpY;
                float rightZ = cosine * oldZ + sine * oldUpZ;
                float upX = cosine * oldUpX - sine * oldX;
                float upY = cosine * oldUpY - sine * oldY;
                float upZ = cosine * oldUpZ - sine * oldZ;
                float sumX = 0.0f;
                float sumY = 0.0f;
                float side;
                float moveX;
                float moveY;
                float moveZ;
                float velocityX;
                float velocityY;
                float velocityZ;
                float square;
                float x;
                float y;
                float z;
                float tipX;
                float tipY;
                float tipZ;
                float range;
                Target *target;
                VEC3 spot;
                VEC3 point;
                VEC3 normal;
                unsigned int i;

                p->age -= step;
                Set(&p->right, rightX, rightY, rightZ);
                Set(&p->up, upX, upY, upZ);
                for (i = 0; i < 2; i++) {
                    float s = p->rings[i].sine;
                    float c = p->rings[i].cosine;
                    float ringX = p->rings[i].x;
                    float ringY = p->rings[i].y;
                    float turnedX = c * ringX - s * ringY;
                    float turnedY = c * ringY + s * ringX;

                    p->rings[i].x = turnedX;
                    p->rings[i].y = turnedY;
                    sumX += turnedX;
                    sumY += turnedY;
                }
                side = p->radius + sumX;
                moveX = side * rightX + sumY * upX;
                moveY = side * rightY + sumY * upY;
                moveZ = side * rightZ + sumY * upZ;
                target = GCSWORLD_FindNearestInCircle__FPC4VEC3fii(&p->target, seekRange, 0xC, 0xC);
                if (target != 0) {
                    float targetX = target->pos.x;
                    float targetY = target->pos.y;
                    float targetZ = target->pos.z;
                    float toX;
                    float toY;
                    float toZ;
                    float k;

                    Set(&p->target, targetX, targetY, targetZ);
                    toX = targetX - p->start.x;
                    toY = targetY - p->start.y;
                    toZ = targetZ - p->start.z;
                    k = pull / Sqrt(toX * toX + toY * toY + toZ * toZ);
                    moveX += toX * k;
                    moveY += toY * k;
                    moveZ += toZ * k;
                } else {
                    Copy(&p->target, &p->origin);
                }
                velocityX = p->direction.x * travel + moveX;
                velocityY = p->direction.y * travel + moveY;
                velocityZ = p->direction.z * travel + moveZ;
                square = velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ;
                if (square > 0.0001f) {
                    float inverse = 1.0f / Sqrt(square);

                    Set(&spot, velocityX * inverse, velocityY * inverse, velocityZ * inverse);
                    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&p->right, &p->up, &spot, &p->up, &p->right);
                    Copy(&p->direction, &spot);
                    velocityX = p->direction.x * travel;
                    velocityY = p->direction.y * travel;
                    velocityZ = p->direction.z * travel;
                }
                x = p->start.x + velocityX;
                y = p->start.y + velocityY;
                z = p->start.z + velocityZ;
                tipX = x + p->direction.x * length;
                tipY = y + p->direction.y * length;
                tipZ = z + p->direction.z * length;
                Set(&spot, tipX, tipY, tipZ);
                p->trail = GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(trail, &p->end, &spot, p, p->trail);
                Set(&p->start, x, y, z);
                Set(&p->origin, x, y, z);
                Set(&p->end, tipX, tipY, tipZ);
                if (GCSWORLD_CollideSphere__FPfP4VEC3T1PC4VEC3fii(&range, &point, &normal, &p->start, hitRadius, 2, 2) == 0) {
                    p++;
                    continue;
                }
                Copy(&p->origin, &point);
            }
            p->trail = GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(trail, &p->end, &p->origin, p, p->trail);
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(burst, &p->origin);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(5, &p->origin, 0, 0, 0);
            GCSWORLD_DamageInSphere__FPC4VEC3fPC11GCS_HitInfoii(&p->origin, settings->blast_range, settings->hit, 0x10, 0x10);
            GCS_PlayerMissileDestroy__FP22GCS_PlayerMissileActor(p);
            end--;
            if (p != end)
                *p = *end;
        } while (p != end);
        pool->count = end - pool->particles;
    }
}
