/* GCLASER_DoChargeEffect__FP4Moby -- 680 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the charge particles at both muzzles of Giant Clank's laser, and
 * darkens the screen as the charge range shrinks.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

typedef struct LaserState {
    char pad_00[0x1C];
    float emitTime[2];                      /* 0x1C */
} LaserState;

typedef struct Moby {
    char pad_00[0x58];
    LaserState *state;                      /* 0x58 */
    char pad_5C[0x14];
    float range;                            /* 0x70 */
} Moby;

typedef struct DUST_ConeEmitter {
    MATRIX43 matrix;                        /* 0x00 */
    char pad_30[0x1C];
    Moby *parent;                           /* 0x4C */
} DUST_ConeEmitter;

/* The registered particle system: its index in the system table. */
typedef struct ParticleSystemRef {
    int index;                              /* 0x00 */
} ParticleSystemRef;

typedef struct DrawObj {
    char pad_00[0x20];
    struct {
        unsigned int colored : 1;
        unsigned int is2D : 1;
        unsigned int f2 : 1;
        unsigned int scissorOn : 1;
        unsigned int scissorFirst : 1;
        unsigned int scissorLast : 1;
        unsigned int f6 : 1;
        unsigned int rest : 25;
    } flags;                                /* 0x20 */
} DrawObj;

typedef struct DrawObjManager {
    char pad_00[0x254C];
    DrawObj obj2D[0x2BC];                   /* 0x254C */
    char pad_87BC[0x4260];
    short n3D;                              /* 0xCA1C */
    short n2D;                              /* 0xCA1E */
} DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    DrawObjManager *instance;               /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern float D_L32_0021E908;
extern VEC3 D_L32_0021E7D0;
extern VEC3 D_L32_0021E7DC;
extern ParticleSystemRef D_L32_0021E8B4;
extern DUST_ConeEmitter D_L32_0021E8B8;

extern float floorf(float x);
extern unsigned int fptoui(float x);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count,
    float start, float step);
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);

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

/* Emits as many particles as fit in the time gathered so far, and keeps the rest. */
static __inline__ void EmitOverTime(int system, const DUST_ConeEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

static __inline__ DrawObj *Last2DDrawObj(DrawObjManager *mgr)
{
    return mgr->n2D > 0 ? &mgr->obj2D[mgr->n2D - 1] : &mgr->obj2D[0];
}

void GCLASER_DoChargeEffect__FP4Moby(Moby *self)
{
    LaserState *state = self->state;

    D_L32_0021E8B8.parent = self;
    VEC_Set(&D_L32_0021E8B8.matrix.row[2], 0.0f, 0.0f, 1.0f);
    VEC_Set(&D_L32_0021E8B8.matrix.row[1], 0.0f, 1.0f, 0.0f);
    VEC_Set(&D_L32_0021E8B8.matrix.row[0], 1.0f, 0.0f, 0.0f);
    VEC_Copy(&D_L32_0021E8B8.matrix.pos, &D_L32_0021E7D0);
    EmitOverTime(D_L32_0021E8B4.index, &D_L32_0021E8B8, &state->emitTime[0], D_L32_0021E908);

    VEC_Copy(&D_L32_0021E8B8.matrix.pos, &D_L32_0021E7DC);
    EmitOverTime(D_L32_0021E8B4.index, &D_L32_0021E8B8, &state->emitTime[1], D_L32_0021E908);

    if (HUD_DrawRectangleSimpleArea__FssssUi(0, 0, 480, 272,
            fptoui((1.0f - self->range / 12.0f) * 95.0f) << 24)) {
        Last2DDrawObj(_14DrawObjManager$s_singletonInstance.instance)->flags.f6 = 1;
    }
}
