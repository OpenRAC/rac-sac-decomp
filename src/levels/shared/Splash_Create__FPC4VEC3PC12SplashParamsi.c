/* Splash_Create__FPC4VEC3PC12SplashParamsi -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a number of splash drops at a position, each with a random direction
 * and speed taken from the ranges of the parameters.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SplashParams {
    float size;                     /* 0x00 */
    float minAngle;                 /* 0x04 */
    float maxAngle;                 /* 0x08 */
    float minSpeed;                 /* 0x0C */
    float maxSpeed;                 /* 0x10 */
    float gravity;                  /* 0x14 */
} SplashParams;

typedef struct Splash {
    VEC3 pos;                       /* 0x00 */
    float size;                     /* 0x0C */
    float age;                      /* 0x10 */
    float speedX;                   /* 0x14 */
    float speedY;                   /* 0x18 */
    float startSize;                /* 0x1C */
    float phase;                    /* 0x20 */
    float gravity;                  /* 0x24 */
    struct Splash *next;            /* 0x28 */
} Splash;

typedef struct ACTOR_Troupe {
    char pad_00[0x18];
} ACTOR_Troupe;

extern ACTOR_Troupe D_L01_003B2AF0;
extern Splash *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, ACTOR_Troupe *troupe, int wanted);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

void Splash_Create__FPC4VEC3PC12SplashParamsi(const VEC3 *pos, const SplashParams *params, int wanted)
{
    int count;

    while (wanted > 0) {
        Splash *p = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, &D_L01_003B2AF0, wanted);
        Splash *end;

        if (count == 0) {
            return;
        }
        wanted -= count;
        for (end = p + count; p != end; p++) {
            float speed, angle, cosine, sine;

            p->pos.x = pos->x;
            p->pos.y = pos->y;
            p->pos.z = pos->z;
            p->startSize = params->size;
            p->size = params->size;
            p->age = 0.0f;
            speed = RandomRange(params->minSpeed, params->maxSpeed);
            angle = RandomRange(params->minAngle, params->maxAngle);
            cosine = cosf(angle);
            sine = SinFromCos(angle, cosine);
            p->gravity = params->gravity;
            p->speedX = sine * speed;
            p->speedY = cosine * speed;
            p->phase = (float)rand() * 4.656613e-10f;
        }
    }
}
