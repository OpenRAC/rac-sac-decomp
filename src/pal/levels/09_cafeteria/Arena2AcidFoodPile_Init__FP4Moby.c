/* Arena2AcidFoodPile_Init__FP4Moby -- 536 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares the oscillation of the acid food pile's size with a random speed, then hides
 * six of its model groups and shows up to one of them again.
 * The random part of the speed starts at zero, which is still added. The oscillation starts
 * at angle zero, whose cosine and sine the retail code still computes.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyType MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
} Moby;

/* A point on a circle and the rotation it makes in each step. */
typedef struct Rotor {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float stepCos;                  /* 0x08 */
    float stepSin;                  /* 0x0C */
} Rotor;

typedef struct FoodPileState {
    Rotor rotor;
    float scale;                    /* 0x10 */
} FoodPileState;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.65661287e-10f * range + low;
}

static __inline__ float Sine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void InitRotor(Rotor *rotor, float radius, float angle, float speed)
{
    float c = cosf(angle);
    float s = Sine(angle, c);
    float stepC = cosf(speed);

    rotor->stepSin = Sine(speed, stepC);
    rotor->stepCos = stepC;
    rotor->x = c * radius;
    rotor->y = s * radius;
}

int Arena2AcidFoodPile_Init__FP4Moby(Moby *self)
{
    FoodPileState *state = self->state;
    float speed = RandomRange(0.0f, 0.7853982f * (1.0f / 25.0f)) + 1.9198622f * (1.0f / 25.0f);
    unsigned int i;
    unsigned int count;
    unsigned short *groups;

    InitRotor(&state->rotor, 0.05f, 0.0f, speed);
    groups = &self->drawFlags;
    for (i = 1; i < 7; i++)
        MOBY_SetGroupVisibilityMask__FPUsUcb(groups, i, 0);
    count = RandomInt(2);
    for (i = 0; i < count; i++)
        MOBY_SetGroupVisibilityMask__FPUsUcb(groups, RandomInt(6) + 1, 1);
    self->flags |= 0x800000;
    state->scale = 0.0f;
    return 1;
}
