/* PostAnimCallback__17ExpatGondola_FireP4Moby -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the requested laser shot from the muzzle bone towards the target, or straight
 * ahead when the target is at the muzzle.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct FireData {
    VEC3 target;                    /* 0x00 */
    VEC2 step;                      /* 0x0C */
    unsigned char bursts;           /* 0x14 */
    unsigned int substate;          /* 0x18 */
    int laser;                      /* 0x1C */
} FireData;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    FireData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_Fire {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_Fire;

extern float sqrtf(float x);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void ExpatShared_EmitLaser__FPC4VEC3T0UiUi(const VEC3 *start, const VEC3 *dir, unsigned int color,
                                                  unsigned int flags);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

void PostAnimCallback__17ExpatGondola_FireP4Moby(ExpatGondola_Fire *self, Moby *moby)
{
    FireData *fire = self->machine->data;

    if (fire->laser == 1) {
        VEC3 start;
        VEC3 dir;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &start, 0x14, 1, 0);
        Subtract(&dir, &fire->target, &start);
        NormalizeOr(&dir, &moby->forward);
        ExpatShared_EmitLaser__FPC4VEC3T0UiUi(&start, &dir, 0x1A3F3720, 0);
        fire->laser = 2;
    }
}
