/* FireProjectile__17ArenaAmoeboid_BudPC4VEC3 -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws one small amoeboid out of a budding amoeboid, when fewer than twelve are alive. It leaves
 * from the opening for the current size, towards the origin of the level, at a random speed and with a
 * fixed upward part, turned by a random angle that shrinks with the distance from the origin.
 *
 * The direction is turned in place: the turn copies its height onto itself, and no instruction is
 * left of that copy; without it the retail code would not read the height before the position.
 *
 * As in the retail code, the position of the parent is copied into the start point and overwritten
 * with the opening before any use, the direction is cleared before all three parts of it are set, the
 * lower limit of the random speed is added although it is zero, and the loop runs only once but keeps
 * its counter and its test. The target is an argument that is never read.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Navigate Navigate;
typedef struct Moby Moby;

typedef struct AmoeboidSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} AmoeboidSlot;

typedef struct ArenaAmoeboidData {
    char pad_00[0x20];
    Moby *controller;               /* 0x20 */
    char pad_24[0x7C];
    int size;                       /* 0xA0 */
} ArenaAmoeboidData;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    Navigate *navigate;             /* 0x54 */
    void *data;                     /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaAmoeboid_Bud {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ArenaAmoeboid_Bud;

extern const VEC3 D_L03_002D4430[];
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern Moby *ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(Moby *parent, const VEC3 *pos, const VEC3 *target, Navigate *navigate, Moby *controller);
extern void ArenaAmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern void Arena_ReCalcXPForChallenge_SpawnMoby__FP4Moby(Moby *moby);

/* Sine of an angle in [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* A random number between two bounds. */
static __inline__ float RandomRange(float low, float high)
{
    return (high - low) * (rand() * (1.0f / 2147483648.0f)) + low;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* Turns a vector about the vertical axis. */
static __inline__ void RotateY(VEC3 *out, const VEC3 *in, float cosine, float sine)
{
    float x = in->x;
    float z = in->z;

    out->x = x * cosine + z * sine;
    out->y = in->y;
    out->z = z * cosine - x * sine;
}

static __inline__ int CountAlive(const AmoeboidSlot *slots)
{
    int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby) {
            count++;
        }
    }
    return count;
}

void FireProjectile__17ArenaAmoeboid_BudPC4VEC3(ArenaAmoeboid_Bud *self, const VEC3 *target)
{
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    ArenaAmoeboidData *data = moby->data;
    int i;

    for (i = 0; i < 1; i++) {
        if ((unsigned int)CountAlive(data->controller->data) < 12) {
            VEC3 pos;
            VEC3 end;
            VEC3 dir = { 0.0f, 0.0f, 0.0f };
            VEC3 offset;
            float speed, angle, limit, cosine, sine;
            Moby *small;

            VEC_Copy(&pos, &moby->pos);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&offset, moby, &D_L03_002D4430[data->size]);
            VEC_Copy(&pos, &offset);
            dir.x = -offset.x;
            dir.y = 0.0f;
            dir.z = -offset.z;
            speed = RandomRange(0.0f, 1.0f) / sqrtf(LengthSq(&dir));
            dir.x = speed * dir.x;
            dir.z = speed * dir.z;
            dir.y = 0.8f;
            angle = RandomRange(-3.1415927f, 3.1415927f);
            limit = 100.0f / LengthSq(&pos);
            if (!(limit > 1.0f)) {
                angle *= limit;
            }
            cosine = cosf(angle);
            sine = SinFromCos(angle, cosine);
            RotateY(&dir, &dir, cosine, sine);
            VEC_Add(&pos, &pos, &dir);
            VEC_Add(&end, &pos, &dir);
            small = ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(moby, &pos, &end, navigate, data->controller);
            ArenaAmoeboidSmall_AddController__FP4Moby(small);
            Arena_ReCalcXPForChallenge_SpawnMoby__FP4Moby(small);
        }
    }
}
