/* Ryno_HasFired__FP4Moby -- 308 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Switches the actor into its fired state: spends one use of the gadget entry,
 * kicks the camera with a direction scaled by the table value, starts the flash
 * and blend when the gadget is transformed, and sets the state fields.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1A3DA8.c
 * (owner direction and state shape); the gadget queries and effects are from the listing.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    Vec3 dir;
} Owner;

typedef struct {
    Owner *owner_00;
    int state_04;
    char pad_08[0x118];
    unsigned char flag_120;
} Extra;

typedef struct {
    char pad_00[0x45];
    unsigned char mode_45;
    char pad_46[0x12];
    Extra *extra_58;
    char pad_5C[0x14];
    float timer_70;
} Actor;

typedef struct {
    char pad_00[0x60];
    int uses_60;
} Entry;

extern float D_L03_002D80A0[];

extern Entry *GADGET_GetData__FUi(unsigned int id);
extern int GADGET_IsTransformed__FUi(unsigned int id);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(float *v);
extern void SimpleFlash_Spawn__FiPC4VEC3fUiffUi16ParticleTexturesT1(int a, void *b, float c, unsigned int d,
                                                                   float e, float f, unsigned int g, int h, int i);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Actor *m, unsigned int anim, float speed, int a, int b, float c);

static __inline__ void Scale3(float *out, float *in, float k)
{
    out[0] = k * in[0];
    out[1] = k * in[1];
    out[2] = k * in[2];
}

void Ryno_HasFired__FP4Moby(Actor *self)
{
    Extra *x;
    Owner *o;
    Entry *e;
    int idx;
    float v[3];

    x = self->extra_58;
    o = x->owner_00;
    e = GADGET_GetData__FUi(10);
    idx = GADGET_IsTransformed__FUi(10);
    self->timer_70 = 20.0f;
    Scale3(v, (float *)&o->dir, D_L03_002D80A0[idx]);
    CAMSHAKE_VelocityImpulse__FPC4VEC3(v);
    if (idx != 0) {
        SimpleFlash_Spawn__FiPC4VEC3fUiffUi16ParticleTexturesT1(0, 0, 5.0f, 0xFFFFFFFFu, 0.0f, 0.75f, 0, 0xBB, 0);
    }
    x->state_04 = 3;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.1f, 0, 1, 0.0f);
    self->mode_45 = 8;
    e->uses_60 = e->uses_60 - 1;
    if (e->uses_60 != 0) {
        x->flag_120 = 1;
    }
}
