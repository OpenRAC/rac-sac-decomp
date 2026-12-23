/* GCS_EnemyBombActorUpdate__FP12ACTOR_Troupe -- 2628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates every enemy bomb of the troupe: flies and steers it towards the player's
 * ship, feeds its engine flames and enters it in the collision grid. A bomb that hits
 * the ship, reaches the ship's plane or runs out of time is detonated; an exploding
 * bomb damages the ship while its blast sphere grows and is removed afterwards.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct FlameSource {
    VEC3 position;
    VEC3 direction;
} FlameSource;

typedef struct FlameConfig {
    int words[17];
} FlameConfig;

typedef struct FlameEmitter {
    const FlameSource *previous;            /* 0x00 */
    const FlameSource *current;             /* 0x04 */
    const FlameConfig *config;              /* 0x08 */
} FlameEmitter;

typedef struct GCS_HitInfo {
    int unk_00;
    float damage;                           /* 0x04 */
    int unk_08[8];
} GCS_HitInfo;

typedef struct FlameRate {
    float rate;                             /* 0x00 */
    FlameConfig config;                     /* 0x04 */
} FlameRate;

typedef struct BombConfig {
    int unk_00;
    float speed;                            /* 0x04 */
    float homing;                           /* 0x08 */
    char pad_0C[0x10];
    float blastStartRadius;                 /* 0x1C */
    float blastEndRadius;                   /* 0x20 */
    char pad_24[0x1C];
    GCS_HitInfo hit;                        /* 0x40 */
    FlameRate flames[2];                    /* 0x68 */
} BombConfig;

typedef struct Bomb {
    MATRIX43 matrix;                        /* 0x00 */
    float timer;                            /* 0x30 */
    FlameSource flameSource;                /* 0x34 */
    unsigned char homing;                   /* 0x4C */
    unsigned char exploding;                /* 0x4D */
    char pad_4E[2];
    float rollCos;                          /* 0x50 */
    float rollSin;                          /* 0x54 */
    void *collider;                         /* 0x58 */
    float flamePhase[2];                    /* 0x5C */
} Bomb;

typedef struct Block {
    struct Block *next;                     /* 0x00 */
    char pad_04[8];
    Bomb *bombs;                            /* 0x0C */
    int count;                              /* 0x10 */
} Block;

typedef struct Troupe {
    char pad_00[8];
    Block *blocks;                          /* 0x08 */
    char pad_0C[0x18];
    const BombConfig *config;               /* 0x24 */
    float timeStep;                         /* 0x28 */
    int unk_2C;
    float flameOffset;                      /* 0x30 */
    int unk_34;
    float colliderRadius;                   /* 0x38 */
    float blastStep;                        /* 0x3C */
    int flameSystems[2];                    /* 0x40 */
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
extern unsigned char D_L24_00223D20;

extern float floorf(float x);
extern float sqrtf(float x);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern void DEBUGDRAW_DrawSphere__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int color);
extern void GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(const VEC3 *pos, const VEC3 *direction,
    const GCS_HitInfo *hit);
extern void GCS_EnemyBombDestroy__FP18GCS_EnemyBombActor(Bomb *bomb);
extern void GCS_EnemyBombDetonate__FPC19GCS_EnemyBombTroupeP18GCS_EnemyBombActor(
    const Troupe *troupe, Bomb *bomb);
extern void EmitParticles__FiPC16JET_FlameEmitteriff(int system, const FlameEmitter *emitter,
    int count, float start, float step);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *direction,
    const VEC3 *oldUp, const VEC3 *oldLeft);

static __inline__ void VEC_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Fills an entry of the collision grid. */
static __inline__ void SetEntry(GridEntry *entry, const VEC3 *pos, float radius, int mask,
    void *collider)
{
    entry->position = *pos;
    entry->radius = radius;
    entry->mask = mask;
    entry->collider = collider;
}

/* Enters a sphere in the cell of the collision grid that holds its centre. */
static __inline__ void AddCollider(const World *world, const VEC3 *pos, float radius, int mask,
    void *collider)
{
    float x = VEC_Dot(pos, &world->camera.row[0]);
    float y = VEC_Dot(pos, &world->camera.row[1]);
    int column = (int)((x - -96.0f) * 0.083333336f);
    int line = (int)((y - -48.0f) * 0.083333336f);
    int outside = (column < 0 || column >= 16) | (line < 0) | (line >= 8);

    if (!outside) {
        GridCell *cell = &world->cells[line * 16 + column];

        if (cell->count < 64) {
            SetEntry(&cell->entries[cell->count], pos, radius, mask, collider);
            cell->count++;
        }
    }
}

static __inline__ void DamageShip(float x, float y, float z, const VEC3 *direction,
    const GCS_HitInfo *hit)
{
    VEC3 pos;

    VEC_Set(&pos, x, y, z);
    GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(&pos, direction, hit);
}

/* Emits the flames of one engine; the phase keeps the fraction of a particle left over. */
static __inline__ void UpdateFlame(float rate, float *phase, int system,
    const FlameEmitter *emitter)
{
    float step;
    float start;
    float end;
    float count;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    start = *phase;
    end = start + rate;
    count = floorf(end);
    if (count > 0.0f) {
        EmitParticles__FiPC16JET_FlameEmitteriff(system, emitter, (int)count,
            (1.0f - start) * step, step);
        *phase = end - count;
    } else {
        *phase = end;
    }
}

void GCS_EnemyBombActorUpdate__FP12ACTOR_Troupe(Troupe *troupe)
{
    const BombConfig *config = troupe->config;
    float timeStep = troupe->timeStep;
    float shipX = g_gcs.shipPosition.x;
    float shipY = g_gcs.shipPosition.y;
    float shipZ = g_gcs.shipPosition.z;
    float shipRadiusSq = g_gcs.shipRadius * g_gcs.shipRadius;
    float coefficient = MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
    float flameOffset = troupe->flameOffset;
    float homing = config->homing * coefficient;
    float speed = config->speed * coefficient;
    float colliderRadius = troupe->colliderRadius;
    float planeX = D_L24_003A30A8.camera.row[2].x;
    float planeY = D_L24_003A30A8.camera.row[2].y;
    float planeZ = D_L24_003A30A8.camera.row[2].z;
    float planeDistance = shipX * planeX + shipY * planeY + shipZ * planeZ;
    Block *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        Bomb *bomb = block->bombs;
        Bomb *end = bomb + block->count;

        do {
            float timer = bomb->timer;

            if (bomb->exploding) {
                int done = 0;

                if (timer < 0.0f) {
                    done = 1;
                } else {
                    float x = bomb->matrix.row[3].x;
                    float y = bomb->matrix.row[3].y;
                    float z = bomb->matrix.row[3].z;
                    float radius = config->blastEndRadius
                        + (config->blastStartRadius - config->blastEndRadius) * timer;
                    float reach = radius + g_gcs.shipRadius;
                    float dx, dy, dz;

                    if (D_L24_00223D20) {
                        DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&bomb->matrix.row[3], radius,
                            0xFF0000FF);
                    }
                    dx = shipX - x;
                    dy = shipY - y;
                    dz = shipZ - z;
                    if (dx * dx + dy * dy + dz * dz < reach * reach) {
                        DamageShip(x, y, z, &bomb->matrix.row[2], &config->hit);
                        done = 1;
                    }
                }
                if (done) {
                    GCS_EnemyBombDestroy__FP18GCS_EnemyBombActor(bomb);
                    end--;
                    if (bomb != end) {
                        *bomb = *end;
                    }
                } else {
                    bomb->timer = timer - troupe->blastStep;
                    bomb++;
                }
                continue;
            }

            if (!(timer < 0.0f)) {
                float s = bomb->rollSin;
                float c = bomb->rollCos;
                float leftX = bomb->matrix.row[0].x;
                float leftY = bomb->matrix.row[0].y;
                float leftZ = bomb->matrix.row[0].z;
                float upX = bomb->matrix.row[1].x;
                float upY = bomb->matrix.row[1].y;
                float upZ = bomb->matrix.row[1].z;
                float forwardX = bomb->matrix.row[2].x;
                float forwardY = bomb->matrix.row[2].y;
                float forwardZ = bomb->matrix.row[2].z;
                float velocityX, velocityY, velocityZ;
                float x, y, z;
                float height;

                bomb->timer = timer - timeStep;
                VEC_Set(&bomb->matrix.row[0], c * leftX + s * upX, c * leftY + s * upY,
                    c * leftZ + s * upZ);
                VEC_Set(&bomb->matrix.row[1], c * upX - s * leftX, c * upY - s * leftY,
                    c * upZ - s * leftZ);
                velocityX = forwardX * speed;
                velocityY = forwardY * speed;
                velocityZ = forwardZ * speed;
                x = bomb->matrix.row[3].x + velocityX;
                y = bomb->matrix.row[3].y + velocityY;
                z = bomb->matrix.row[3].z + velocityZ;
                height = x * planeX + y * planeY + z * planeZ - planeDistance;
                if (height <= 0.0f) {
                    float slope = forwardX * planeX + forwardY * planeY + forwardZ * planeZ;

                    if (__builtin_fabsf(slope) > 1.0f / 1024.0f) {
                        float t = -height / slope;

                        x += forwardX * t;
                        y += forwardY * t;
                        z += forwardZ * t;
                    }
                    bomb->exploding = 1;
                    VEC_Set(&bomb->matrix.row[3], x, y, z);
                } else {
                    float dx = shipX - x;
                    float dy = shipY - y;
                    float dz = shipZ - z;
                    float distanceSq = dx * dx + dy * dy + dz * dz;

                    VEC_Set(&bomb->matrix.row[3], x, y, z);
                    if (distanceSq < shipRadiusSq) {
                        DamageShip(x, y, z, &bomb->matrix.row[2], &config->hit);
                    } else {
                        FlameEmitter emitter;
                        FlameSource source;
                        unsigned int i;

                        source.position.x = x + forwardX * flameOffset;
                        source.position.y = y + forwardY * flameOffset;
                        source.position.z = z + forwardZ * flameOffset;
                        source.direction.x = -forwardX;
                        source.direction.y = -forwardY;
                        source.direction.z = -forwardZ;
                        emitter.previous = &bomb->flameSource;
                        emitter.current = &source;
                        for (i = 0; i < 2; i++) {
                            emitter.config = &config->flames[i].config;
                            UpdateFlame(config->flames[i].rate, &bomb->flamePhase[i],
                                troupe->flameSystems[i], &emitter);
                        }
                        bomb->flameSource = source;

                        if (bomb->homing) {
                            float scale = homing / sqrtf(distanceSq);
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

                                if (directionX * pullX + directionY * pullY + directionZ * pullZ
                                    < -1.0f / 1024.0f) {
                                    bomb->homing = 0;
                                } else {
                                    VEC3 direction;

                                    VEC_Set(&direction, directionX, directionY, directionZ);
                                    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&bomb->matrix.row[0],
                                        &bomb->matrix.row[1], &direction, &bomb->matrix.row[1],
                                        &bomb->matrix.row[0]);
                                    VEC_Copy(&bomb->matrix.row[2], &direction);
                                }
                            }
                        }
                        AddCollider(&D_L24_003A30A8, &bomb->matrix.row[3], colliderRadius, 0x17,
                            &bomb->collider);
                        bomb++;
                        continue;
                    }
                }
            }

            GCS_EnemyBombDetonate__FPC19GCS_EnemyBombTroupeP18GCS_EnemyBombActor(troupe, bomb);
            if (bomb->exploding) {
                bomb->timer = 1.0f;
            } else {
                GCS_EnemyBombDestroy__FP18GCS_EnemyBombActor(bomb);
                end--;
                if (bomb != end) {
                    *bomb = *end;
                }
            }
        } while (bomb != end);
        block->count = end - block->bombs;
    }
}
