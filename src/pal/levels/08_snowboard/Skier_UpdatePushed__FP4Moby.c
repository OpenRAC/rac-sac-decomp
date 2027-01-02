/* Skier_UpdatePushed__FP4Moby -- 456 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Skier pushed aside by a blow: slides back on a spring and skis normally
 * again once he has come to rest and the animation is over.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyCar_UpdatePushed__FP4Moby.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;
    char pad_40[5];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47;
    struct ANIM_Mixer *anim;   /* 0x48 */
    char pad_4C[8];
    void *data;             /* 0x54 */
    void *vars;             /* 0x58 */
    char pad_5C[0x1C];
    unsigned int unk_78_0 : 16; /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

typedef struct VehicleHit {
    char pad_00[0xC];
    unsigned short flags;   /* 0x0C */
    char pad_0E[0xA];
} VehicleHit;

typedef struct Skier {
    VEC3 up;                /* 0x00 */
    char pad_0C[0x12];
    unsigned char onGround; /* 0x1E */
    char pad_1F[0x15];
    VEC3 impulse;           /* 0x34 */
    int unk_40;
    VEC3 velocity;          /* 0x44 */
    float gravityVel;       /* 0x50 */
    char pad_54[0xC];
    VehicleHit hits[2];     /* 0x60 */
    const void *vtable;     /* 0x90 */
    float pushPos, pushVel; /* 0x94 */
    const Moby *obstacle;   /* 0x9C */
    int bodyAnim;           /* 0xA0 */
} Skier;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

/* Blends to a new animation of the whole body. */
static __inline__ void SetBodyAnim(Moby *moby, int anim)
{
    ((Skier *)moby->vars)->bodyAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

typedef struct VehicleConfig { int data[20]; } VehicleConfig;

extern const VehicleConfig D_L08_001F0440;
extern float fabsf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *m, int b);
extern void Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(Moby *m, VEC3 *look, float steer, const VehicleConfig *c);
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VehicleEnemy_Moved__FP4Moby(Moby *m);

static __inline__ void MarkHit(VehicleHit *h, int bit) { h->flags |= bit; }

/* Points the model along the vehicle and scales it. */
static __inline__ void Orient(Moby *moby, const VEC3 *up, const VEC3 *look, float scale)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, up, look);
    Vec3Copy(&moby->mat.up, up);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->mat, scale, scale, scale);
}

/* Gravity of a vehicle that is out of control. */
static __inline__ void Fall(Skier *v)
{
    if (!v->onGround)
        v->gravityVel -= 20.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
}

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n + goal;
    *vel = v - n * step;
}

void Skier_UpdatePushed__FP4Moby(Moby *moby)
{
    Skier *v = moby->vars;
    VEC3 look;

    Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(moby, &look, 0.0f, &D_L08_001F0440);
    Fall(v);
    v->velocity.y += v->gravityVel;
    SpringTo(&v->pushPos, &v->pushVel, 0.0f, 7.0f * (1.0f / 25.0f), 0.79188955f);
    v->velocity.x += v->pushPos;
    if (fabsf(v->pushPos) < 0.5f * (1.0f / 25.0f) && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        moby->mode = 0;
        SetBodyAnim(moby, 0);
    }
    MarkHit(&v->hits[0], 8);
    MarkHit(&v->hits[1], 8);
    Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L08_001F0440, 0);
    Orient(moby, &v->up, &look, 0.6f);
    VehicleEnemy_Moved__FP4Moby(moby);
}
