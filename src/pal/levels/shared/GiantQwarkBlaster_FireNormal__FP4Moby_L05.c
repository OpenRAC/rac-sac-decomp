/* GiantQwarkBlaster_FireNormal__FP4Moby -- 472 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fires one laser bolt at the current target, or straight ahead without one,
 * and plays the shot sound.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct BlasterState {
    char pad_00[4];
    float cooldown;         /* 0x04 */
    char pad_08[0x28];
    struct Moby *target;    /* 0x30 */
    char pad_34[0x52];
    unsigned char unk_86;   /* 0x86 */
} BlasterState;

typedef struct Moby {
    VEC3 right;             /* 0x00 */
    float rightW;
    VEC3 up;                /* 0x10 */
    float upW;
    VEC3 forward;           /* 0x20 */
    float forwardW;
    VEC3 pos;               /* 0x30 */
    float posW;
    char pad_40[5];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0x11];
    BlasterState *state;    /* 0x58 */
} Moby;

extern VEC3 D_L05_00238630;
extern int D_L05_00337410[];
extern int D_L05_003369A0[];

extern float sqrtf(float x);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC3 *out, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const Moby *matrix, const VEC3 *v);
extern void LASERBOLTQWARK_Emit__FP21LASERBOLTQWARK_TroupePC4VEC3T1Ui(void *troupe, const VEC3 *pos, const VEC3 *dir, unsigned int flags);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const void *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Makes v a unit vector and returns its old length (0 if it is too short). */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

void GiantQwarkBlaster_FireNormal__FP4Moby(Moby *self)
{
    BlasterState *state = self->state;

    if (self->phase == 0) {
        VEC3 dir;
        VEC3 pos __attribute__((aligned(16)));

        state->cooldown += 7.0f;
        state->unk_86 = 0;
        if (state->target == 0) {
            Negate(&dir, &self->up);
            Normalize(&dir);
        } else {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(state->target, &pos, 1, 0);
            Subtract(&dir, &pos, &self->pos);
            Normalize(&dir);
        }
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, self, &D_L05_00238630);
        LASERBOLTQWARK_Emit__FP21LASERBOLTQWARK_TroupePC4VEC3T1Ui(D_L05_00337410, &pos, &dir, 0);
        self->mode = 4;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L05_003369A0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
