/* Update__21OperaButterflyExplodef -- 600 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the butterfly up: tells the moth, throws enlarged pieces, plays the sound,
 * emits smoke and sparkles and destroys the moby.
 * The smoke's height is written twice, first copied and then raised.
 * The first three rows of the matrix are written twice too, copied and then enlarged.
 * The results of spawning the pieces and of playing the sound are not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct OperaButterflyExplode {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} OperaButterflyExplode;

typedef struct Range { float min, max; } Range;

typedef struct FIRESMOKE_SphereEmitter {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
    float scale;                            /* 0x10 */
    const void *motion;                     /* 0x14 */
    const void *look;                       /* 0x18 */
} FIRESMOKE_SphereEmitter;

typedef struct SparkleEmitter {
    VEC3 pos;                               /* 0x00 */
    Range speed;                            /* 0x0C */
    const void *look;                       /* 0x14 */
} SparkleEmitter;

extern unsigned int g_ob_help_timer;
extern unsigned int D_L18_002141EC;
extern int D_L18_002141D8;
extern int D_L18_002141DC;
extern const char D_L18_0024C970[];
extern const char D_L18_0024C9A8[];
extern const char D_L18_0024C9C8[];
extern const Range D_L18_0024C900;

extern void OperaMothra_AlertButterflyDied__FUi(unsigned int id);
extern int ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(int system, const FIRESMOKE_SphereEmitter *emitter, int count, float a, float b);
extern void Sparkle_Emit__FiPC14SparkleEmitteri(int system, const SparkleEmitter *emitter, int count);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

#define POS(m) ((VEC3 *)&(m)->matrix.row[3])

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleMatrix(MATRIX4 *m, float scale)
{
    Scale(&m->row[0], scale);
    Scale(&m->row[1], scale);
    Scale(&m->row[2], scale);
}

void Update__21OperaButterflyExplodef(OperaButterflyExplode *self, float dt)
{
    MATRIX4 matrix;
    FIRESMOKE_SphereEmitter smoke;
    SparkleEmitter sparkle;

    g_ob_help_timer = 0;
    OperaMothra_AlertButterflyDied__FUi(D_L18_002141EC);
    CopyMatrix(&matrix, &self->machine->moby->matrix);
    ScaleMatrix(&matrix, 2.5f);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&matrix, 0x52F3F73D);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x8B760C70, POS(self->machine->moby), 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    smoke.look = D_L18_0024C9A8;
    smoke.motion = D_L18_0024C970;
    Copy(&smoke.pos, POS(self->machine->moby));
    smoke.pos.y += 1.25f;
    smoke.radius = 0.0f;
    smoke.scale = 1.0f;
    FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(D_L18_002141D8, &smoke, 10, 0.0f, 0.0f);
    sparkle.speed = D_L18_0024C900;
    Copy(&sparkle.pos, &smoke.pos);
    sparkle.look = D_L18_0024C9C8;
    Sparkle_Emit__FiPC14SparkleEmitteri(D_L18_002141DC, &sparkle, 30);
    MOBY_DestroyMoby__FP4MobybN21(self->machine->moby, 1, 1, 1);
}
