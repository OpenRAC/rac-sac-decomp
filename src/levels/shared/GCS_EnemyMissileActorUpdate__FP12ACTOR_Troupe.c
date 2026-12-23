/* GCS_EnemyMissileActorUpdate__FP12ACTOR_Troupe -- 2432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates every enemy missile of the troupe: flies it along a wobbling path, steers
 * it towards the player's ship, draws its trail and enters it in the collision grid.
 * A missile that hits the ship or runs out of time explodes; one that falls behind
 * the camera is removed without an explosion.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCS_HitInfo {
    int unk_00;
    float damage;                           /* 0x04 */
    int unk_08[8];
} GCS_HitInfo;

typedef struct GCSSOUND_Handle {
    int words[5];
} GCSSOUND_Handle;

typedef struct GCS_FIRECRACKER_SortedTrailActor GCS_FIRECRACKER_SortedTrailActor;

typedef struct GCS_EnemyMissileConfig {
    int unk_00;
    float speed;                            /* 0x04 */
    float homing;                           /* 0x08 */
    char pad_0C[0x48];
    float homingHeight;                     /* 0x54 */
    char pad_58[8];
    int trailId;                            /* 0x60 */
    int explosionId;                        /* 0x64 */
    char pad_68[4];
    int explosionSound;                     /* 0x6C */
    GCS_HitInfo hit;                        /* 0x70 */
} GCS_EnemyMissileConfig;

/* A point turning around the path of the missile. */
typedef struct Wobble {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float turnCos;                          /* 0x08 */
    float turnSin;                          /* 0x0C */
} Wobble;

typedef struct GCS_EnemyMissileActor {
    MATRIX3 rotation;                       /* 0x00 */
    VEC3 position;                          /* 0x24 */
    VEC3 pathPosition;                      /* 0x30 */
    float timer;                            /* 0x3C */
    VEC3 trailPosition;                     /* 0x40 */
    GCS_FIRECRACKER_SortedTrailActor *trail;    /* 0x4C */
    unsigned char homing;                   /* 0x50 */
    char pad_51[3];
    float rollCos;                          /* 0x54 */
    float rollSin;                          /* 0x58 */
    float sideOffset;                       /* 0x5C */
    float homingTimer;                      /* 0x60 */
    Wobble wobbles[2];                      /* 0x64 */
    void *collider;                         /* 0x84 */
    GCSSOUND_Handle sound;                  /* 0x88 */
} GCS_EnemyMissileActor;

typedef struct Block {
    struct Block *next;                     /* 0x00 */
    char pad_04[8];
    GCS_EnemyMissileActor *missiles;        /* 0x0C */
    int count;                              /* 0x10 */
} Block;

typedef struct Troupe {
    char pad_00[8];
    Block *blocks;                          /* 0x08 */
    char pad_0C[0x18];
    const GCS_EnemyMissileConfig *config;   /* 0x24 */
    float timeStep;                         /* 0x28 */
    int unk_2C;
    float trailOffset;                      /* 0x30 */
    int unk_34;
    float colliderRadius;                   /* 0x38 */
    float inverseRange;                     /* 0x3C */
    float nearLimit;                        /* 0x40 */
    float limitRange;                       /* 0x44 */
    float homingRadiusSq;                   /* 0x48 */
} Troupe;

typedef struct GridEntry {
    VEC3 position;                          /* 0x00 */
    float radius;                           /* 0x0C */
    int mask;                               /* 0x10 */
    void *collider;                         /* 0x14 */
} GridEntry;

typedef struct GridCell {
    GridEntry *entries;                     /* 0x00 */
    int count;                              /* 0x04 */
} GridCell;

typedef struct World {
    MATRIX43 camera;                        /* 0x00 */
    char pad_30[0xC8];
    GridCell *cells;                        /* 0xF8 */
} World;

typedef struct GcsGlobals {
    char pad_00[0x44050];
    VEC3 shipPosition;                      /* 0x44050 */
    float shipRadius;                       /* 0x4405C */
} GcsGlobals;

extern GcsGlobals g_gcs;
extern World D_L24_003A30A8;

extern float sqrtf(float x);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern void GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(const VEC3 *pos, const VEC3 *direction,
    const GCS_HitInfo *hit);
extern GCS_FIRECRACKER_SortedTrailActor *GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(
    int id, const VEC3 *from, const VEC3 *to, const MATRIX3 *rotation,
    GCS_FIRECRACKER_SortedTrailActor *trail);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source,
    const VEC3 *pos, GCSSOUND_Handle *sound, unsigned char loop, unsigned char force);
extern void GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(GCSSOUND_Handle *sound, const VEC3 *pos);
extern void GCS_EnemyMissileDestroy__FP21GCS_EnemyMissileActorPC22GCS_EnemyMissileConfig(
    GCS_EnemyMissileActor *missile, const GCS_EnemyMissileConfig *config);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *direction,
    const VEC3 *oldUp, const VEC3 *oldLeft);

static __inline__ void VEC_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* The smaller of two numbers, without a branch. */
static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

/* Fills an entry of the collision grid. */
static __inline__ void SetEntry(GridEntry *entry, const VEC3 *pos, float radius, void *collider,
    int mask)
{
    entry->position = *pos;
    entry->radius = radius;
    entry->mask = mask;
    entry->collider = collider;
}

/* Enters a sphere in the cell of the collision grid that holds its centre. */
static __inline__ void AddCollider(const World *world, const VEC3 *pos, float radius,
    void *collider, int mask)
{
    int column = (VEC_Dot(pos, &world->camera.row[0]) - -96.0f) * (1.0f / 12.0f);
    int line = (VEC_Dot(pos, &world->camera.row[1]) - -48.0f) * (1.0f / 12.0f);
    GridCell *cell;

    if ((column < 0 || column >= 16) | (line < 0) | (line >= 8))
        return;
    cell = &world->cells[line * 16 + column];
    if (cell->count < 64) {
        SetEntry(&cell->entries[cell->count], pos, radius, collider, mask);
        cell->count++;
    }
}

static __inline__ void DamageShip(float x, float y, float z, const VEC3 *direction,
    const GCS_HitInfo *hit)
{
    VEC3 pos;

    VEC_Set(&pos, x, y, z);
    GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(&pos, direction, hit);
}

void GCS_EnemyMissileActorUpdate__FP12ACTOR_Troupe(Troupe *troupe)
{
    const GCS_EnemyMissileConfig *config = troupe->config;
    float timeStep = troupe->timeStep;
    float shipX = g_gcs.shipPosition.x;
    float shipY = g_gcs.shipPosition.y;
    float shipZ = g_gcs.shipPosition.z;
    float shipRadiusSq = g_gcs.shipRadius * g_gcs.shipRadius;
    float coefficient = MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
    float trailOffset = troupe->trailOffset;
    float homing = config->homing * coefficient;
    float speed = config->speed * coefficient;
    float colliderRadius = troupe->colliderRadius;
    float inverseRange = troupe->inverseRange;
    float nearLimit = troupe->nearLimit;
    float limitRange = troupe->limitRange;
    float homingHeight = config->homingHeight;
    float homingRadiusSq = troupe->homingRadiusSq;
    int trailId = config->trailId;
    int explosionId = config->explosionId;
    float planeX = D_L24_003A30A8.camera.row[2].x;
    float planeY = D_L24_003A30A8.camera.row[2].y;
    float planeZ = D_L24_003A30A8.camera.row[2].z;
    float cameraX = D_L24_003A30A8.camera.row[3].x;
    float cameraY = D_L24_003A30A8.camera.row[3].y;
    float cameraZ = D_L24_003A30A8.camera.row[3].z;
    float planeDistance = cameraX * planeX + cameraY * planeY + cameraZ * planeZ;
    Block *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        GCS_EnemyMissileActor *missile = block->missiles;
        GCS_EnemyMissileActor *end = missile + block->count;

        do {
            float timer = missile->timer;

            if (!(timer < 0.0f)) {
                float s = missile->rollSin;
                float c = missile->rollCos;
                float oldLeftX = missile->rotation.row[0].x;
                float oldLeftY = missile->rotation.row[0].y;
                float oldLeftZ = missile->rotation.row[0].z;
                float oldUpX = missile->rotation.row[1].x;
                float oldUpY = missile->rotation.row[1].y;
                float oldUpZ = missile->rotation.row[1].z;
                float forwardX = missile->rotation.row[2].x;
                float forwardY = missile->rotation.row[2].y;
                float forwardZ = missile->rotation.row[2].z;
                float leftX = c * oldLeftX + s * oldUpX;
                float leftY = c * oldLeftY + s * oldUpY;
                float leftZ = c * oldLeftZ + s * oldUpZ;
                float upX = c * oldUpX - s * oldLeftX;
                float upY = c * oldUpY - s * oldLeftY;
                float upZ = c * oldUpZ - s * oldLeftZ;
                float velocityX, velocityY, velocityZ;
                float pathX, pathY, pathZ;
                float rise = 0.0f;
                float side = 0.0f;
                float x, y, z;
                float offset;
                float height;
                unsigned int i;

                missile->timer = timer - timeStep;
                VEC_Set(&missile->rotation.row[0], leftX, leftY, leftZ);
                VEC_Set(&missile->rotation.row[1], upX, upY, upZ);
                velocityX = forwardX * speed;
                velocityY = forwardY * speed;
                velocityZ = forwardZ * speed;
                for (i = 0; i < 2; i++) {
                    float turnSin = missile->wobbles[i].turnSin;
                    float turnCos = missile->wobbles[i].turnCos;
                    float oldX = missile->wobbles[i].x;
                    float oldY = missile->wobbles[i].y;
                    float newX = turnCos * oldX - turnSin * oldY;
                    float newY = turnCos * oldY + turnSin * oldX;

                    missile->wobbles[i].x = newX;
                    missile->wobbles[i].y = newY;
                    side += newX;
                    rise += newY;
                }
                offset = missile->sideOffset + side;
                pathX = missile->pathPosition.x + velocityX;
                pathY = missile->pathPosition.y + velocityY;
                pathZ = missile->pathPosition.z + velocityZ;
                x = pathX + offset * leftX + rise * upX;
                y = pathY + offset * leftY + rise * upY;
                z = pathZ + offset * leftZ + rise * upZ;
                height = x * planeX + y * planeY + z * planeZ - planeDistance;
                if (height < 0.0f)
                    goto destroy;
                if (height < homingHeight) {
                    float dx = x - cameraX;
                    float dy = y - cameraY;
                    float dz = z - cameraZ;

                    dx -= height * planeX;
                    dy -= height * planeY;
                    dz -= height * planeZ;
                    if (dx * dx + dy * dy + dz * dz > homingRadiusSq) {
                        missile->homingTimer -= 1.0f;
                        if (missile->homingTimer < 0.0f)
                            missile->homing = 0;
                    }
                }
                {
                    VEC3 trailPosition;
                    float dx = shipX - x;
                    float dy = shipY - y;
                    float dz = shipZ - z;
                    float trailX = x + forwardX * trailOffset;
                    float trailY = y + forwardY * trailOffset;
                    float trailZ = z + forwardZ * trailOffset;
                    float distanceSq;

                    VEC_Set(&trailPosition, trailX, trailY, trailZ);
                    missile->trail = GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(
                        trailId, &missile->trailPosition, &trailPosition, &missile->rotation,
                        missile->trail);
                    VEC_Set(&missile->position, x, y, z);
                    VEC_Set(&missile->pathPosition, pathX, pathY, pathZ);
                    VEC_Set(&missile->trailPosition, trailX, trailY, trailZ);
                    distanceSq = dx * dx + dy * dy + dz * dz;
                    if (distanceSq < shipRadiusSq) {
                        DamageShip(x, y, z, &missile->rotation.row[2], &config->hit);
                    } else {
                        if (missile->homing) {
                            float distance = sqrtf(distanceSq);
                            float scale = homing / distance;
                            float pullX = dx * scale;
                            float pullY = dy * scale;
                            float pullZ = dz * scale;
                            float newX = velocityX + pullX;
                            float newY = velocityY + pullY;
                            float newZ = velocityZ + pullZ;
                            float lengthSq = newX * newX + newY * newY + newZ * newZ;

                            if (lengthSq > 0.0001f) {
                                float inverse = 1.0f / sqrtf(lengthSq);
                                float directionX = newX * inverse;
                                float directionY = newY * inverse;
                                float directionZ = newZ * inverse;
                                float limit = nearLimit
                                    + limitRange * Min(distance * inverseRange, 1.0f);

                                if (directionX * pullX + directionY * pullY + directionZ * pullZ
                                    < limit) {
                                    missile->homing = 0;
                                } else {
                                    VEC3 direction;

                                    VEC_Set(&direction, directionX, directionY, directionZ);
                                    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&missile->rotation.row[0],
                                        &missile->rotation.row[1], &direction,
                                        &missile->rotation.row[1], &missile->rotation.row[0]);
                                    missile->rotation.row[2].x = direction.x;
                                    missile->rotation.row[2].y = direction.y;
                                    missile->rotation.row[2].z = direction.z;
                                }
                            }
                        }
                        AddCollider(&D_L24_003A30A8, &missile->position, colliderRadius,
                            &missile->collider, 0x17);
                        GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(&missile->sound,
                            &missile->position);
                        missile++;
                        continue;
                    }
                }
            }

            missile->trail = GCS_FIRECRACKER_Emit__F36GCS_FIRECRACKER_SortedTrailBuiltinIDPC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(
                trailId, &missile->trailPosition, &missile->position, &missile->rotation,
                missile->trail);
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(explosionId,
                &missile->position);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(config->explosionSound,
                &missile->position, 0, 0, 0);
destroy:
            GCS_EnemyMissileDestroy__FP21GCS_EnemyMissileActorPC22GCS_EnemyMissileConfig(missile,
                config);
            end--;
            if (missile != end)
                *missile = *end;
        } while (missile != end);
        block->count = end - block->missiles;
    }
}
