/* FlyingCar_ActorUpdate__FP12ACTOR_Troupe -- 1008 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every car of the troupe along its lanes, sways it around them, fades it in
 * and out, and gives back the cars that have reached the end. A car that fades out gets its
 * opacity stored before the test, and a second store of 0 when the value was below 0.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Cubic3D {
    float coef[12];
} Cubic3D;

typedef struct CarSoundVtbl {
    char pad_00[0x10];
    short releaseDelta;             /* 0x10 */
    short releaseIndex;
    void (*release)(void *self);    /* 0x14 */
} CarSoundVtbl;

typedef struct CarSound {
    char pad_00[0xC];
    CarSoundVtbl *vtbl;             /* 0x0C */
} CarSound;

typedef struct SpawnerParams {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
    char pad_14[0x4];
    int fadeStep;                   /* 0x18 */
} SpawnerParams;

typedef struct SpawnerState {
    char pad_00[0x4C];
    int laneCount;                  /* 0x4C */
    int carCount;                   /* 0x50 */
    Cubic3D *lanes;                 /* 0x54 */
    unsigned char *laneFlags;       /* 0x58 */
    unsigned char *laneCars;        /* 0x5C */
} SpawnerState;

typedef struct Moby {
    char pad_00[0x54];
    SpawnerParams *params;          /* 0x54 */
    SpawnerState *state;            /* 0x58 */
} Moby;

/* A point turning around the origin by a fixed angle a frame. */
typedef struct Sway {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float stepCos;                  /* 0x08 */
    float stepSin;                  /* 0x0C */
} Sway;

typedef struct FlyingCar_Actor {
    struct FlyingCar_Actor *next;   /* 0x00 */
    Moby *spawner;                  /* 0x04 */
    float time;                     /* 0x08 */
    float rate;                     /* 0x0C */
    unsigned char lane;             /* 0x10 */
    unsigned char alpha;            /* 0x11 */
    unsigned char mode;             /* 0x12 */
    char pad_13[0x1];
    Sway side;                      /* 0x14 */
    Sway up;                        /* 0x24 */
    Sway forward;                   /* 0x34 */
    char pad_44[0x50];
    CarSound *sound;                /* 0x94 */
} FlyingCar_Actor;

typedef struct FlyingCar_ActorList {
    FlyingCar_Actor *first;         /* 0x00 */
    FlyingCar_Actor *free;          /* 0x04 */
} FlyingCar_ActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[0x8];
    FlyingCar_ActorList *actors;    /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[0x8];
    ACTOR_Block *blocks;            /* 0x08 */
} ACTOR_Troupe;

extern float sqrtf(float x);
extern void MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(VEC3 *out, const Cubic3D *cubic, float t);

static __inline__ const Cubic3D *GetLane(const SpawnerState *state, int lane)
{
    return &state->lanes[lane];
}

static __inline__ void Subtract(VEC3 *v, const VEC3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* The part of a path covered in one frame. */
static __inline__ float GetRate(float speed, const VEC3 *path)
{
    return speed / Length(path);
}

static __inline__ void Turn(Sway *sway)
{
    float c = sway->stepCos;
    float s = sway->stepSin;
    float x = sway->x;
    float y = sway->y;

    sway->x = c * x - s * y;
    sway->y = c * y + s * x;
}

static __inline__ void ReleaseSound(FlyingCar_Actor *car)
{
    if (car->sound != 0) {
        car->sound->vtbl->release((char *)car->sound + car->sound->vtbl->releaseDelta);
        car->sound = 0;
    }
}

static __inline__ unsigned char GetLaneIndex(const FlyingCar_Actor *car)
{
    return car->lane;
}

static __inline__ unsigned char GetMode(const FlyingCar_Actor *car)
{
    return car->mode;
}

/* Puts a car at the beginning of its lane and gets the two ends of that lane. */
#define START_LANE(car, state, start, end) \
    do { \
        (car)->time = 0.0f; \
        MU_EvaluateCubic__FP4VEC3PC7Cubic3Df((start), GetLane((state), GetLaneIndex(car)), 0.0f); \
        MU_EvaluateCubic__FP4VEC3PC7Cubic3Df((end), GetLane((state), GetLaneIndex(car)), 1.0f); \
    } while (0)

void FlyingCar_ActorUpdate__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    ACTOR_Block *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        FlyingCar_ActorList *actors = block->actors;
        FlyingCar_Actor **link;
        FlyingCar_Actor *car;
        FlyingCar_Actor *next;
        int count = block->count;

        link = &actors->first;
        for (car = actors->first; car != 0; car = next) {
            SpawnerState *state;
            SpawnerParams *params;
            int alpha;

            next = car->next;
            params = car->spawner->params;
            state = car->spawner->state;
            car->time += car->rate;
            if (car->time > 1.0f) {
                VEC3 start;
                VEC3 end;

                state->laneCars[GetLaneIndex(car)]--;
                car->lane++;
                if (GetLaneIndex(car) + 1 >= state->laneCount)
                    car->mode = 2;
                car->lane %= (unsigned int)state->laneCount;
                state->laneCars[GetLaneIndex(car)]++;
                if (state->laneFlags[GetLaneIndex(car)] == 1)
                    car->mode = 2;
                START_LANE(car, state, &start, &end);
                Subtract(&end, &start);
                car->rate = GetRate(params->speed, &end);
            }
            Turn(&car->side);
            Turn(&car->up);
            Turn(&car->forward);
            switch (GetMode(car)) {
            case 0:
                alpha = car->alpha + params->fadeStep;
                if (alpha >= 256) {
                    car->mode = 1;
                    alpha = 255;
                }
                car->alpha = alpha;
                break;
            case 1:
                car->alpha = 255;
                break;
            case 2:
                alpha = (1.0f - car->time - car->rate * 4.0f) * 255.0f;
                car->alpha = alpha;
                if (alpha < 0) {
                    car->alpha = 0;
                    car->mode = 4;
                }
                break;
            case 4:
                ReleaseSound(car);
                count--;
                state->laneCars[GetLaneIndex(car)]--;
                *link = next;
                car->next = actors->free;
                actors->free = car;
                continue;
            }
            link = &car->next;
        }
        block->count = count;
    }
}
