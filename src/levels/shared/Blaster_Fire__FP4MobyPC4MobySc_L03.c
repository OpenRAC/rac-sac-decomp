/* Blaster_Fire__FP4MobyPC4MobySc -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims from the muzzle at the target object, fires one shot from every muzzle of
 * the given gun and returns whether a shot was created.
 */

typedef struct Moby Moby;

/* State of the blaster: both guns, the light and the glow. */
typedef struct BlasterState {
    char pad_00[4];
    float field_04;                 /* 0x04 */
    unsigned int field_08;          /* 0x08 */
    Moby *second;                   /* 0x0C */
    char pad_10[0x58];
    char light[0x24];               /* 0x68 */
    char glow[0x28];                /* 0x8C */
    float timer;                    /* 0xB4 */
    char pad_B8[1];
    unsigned char field_B9;         /* 0xB9 */
} BlasterState;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
    int ammo;                       /* 0x60 */
} GadgetData;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    BlasterState *state;            /* 0x58 */
};

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void Blaster_GetShotPos__FP4MobyP4VEC4PUiSc(Moby *self, VEC4 *pos, unsigned int *count,
    signed char gun);
extern int Blaster_CreateShot__FP4MobyPC4VEC4T1Ui(Moby *self, const VEC4 *pos, const VEC4 *dir,
    unsigned int level);
extern void Blaster_HasFired__FP4MobyScSc(Moby *self, signed char gun, signed char count);
extern const VEC4 D_L03_002D65F0;
extern float sqrtf(float x);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *pos, int a, int b);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = Dot(v, v);

    if (!(lengthSq < 9.53674316e-07f)) {
        Scale(v, v, 1.0f / sqrtf(lengthSq));
    }
}

int Blaster_Fire__FP4MobyPC4MobySc(Moby *self, const Moby *target, signed char gun)
{
    GadgetData *data;
    int fired;
    VEC4 targetPos;
    VEC4 dir;
    VEC4 muzzle;
    VEC4 pos[2];
    unsigned int count;
    unsigned int i;

    if (self->type->id != 0xE997AD78) {
        return 0;
    }
    data = GADGET_GetData__FUi(2);
    fired = 0;
    MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(target, &targetPos, 0, 0);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&muzzle, self, &D_L03_002D65F0);
    Subtract(&dir, &targetPos, &muzzle);
    Normalize(&dir);
    Blaster_GetShotPos__FP4MobyP4VEC4PUiSc(self, pos, &count, gun);
    for (i = 0; i < count; i++) {
        if (Blaster_CreateShot__FP4MobyPC4VEC4T1Ui(self, &pos[i], &dir, data->level)) {
            fired = 1;
        }
    }
    if (fired) {
        Blaster_HasFired__FP4MobyScSc(self, gun, count);
    }
    return fired;
}
