/* Lvl01TimingController_DrawClankButtFire__FP4Mobyb -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits fire smoke from two points on Clank, except in the later part of his
 * animation 0x1C, optionally only after a successful button press.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct PLAYER {
    Moby base;                  /* 0x000 */
    char pad_40[0x220];
    Moby *clank;                /* 0x260 */
} PLAYER;

typedef struct FIRESMOKE_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
    int unk_0C;                 /* 0x0C */
    float radius;               /* 0x10 */
    const void *config;         /* 0x14 */
    const void *velocity;       /* 0x18 */
} FIRESMOKE_SphereEmitter;

extern PLAYER *g_pActivePlayer;
extern int D_L02_002120CC;
extern const char D_L02_002120D8[];
extern const char D_L02_00212110[];
extern const VEC3 D_L02_00249E20[2];

extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *self);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(int system,
    const FIRESMOKE_SphereEmitter *emitter, int count, float a, float b);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void TransformPoint(VEC3 *out, const Moby *m, const VEC3 *point)
{
    float x = point->x;
    float y = point->y;
    float z = point->z;

    AddScaled(out, (const VEC3 *)&m->pos, (const VEC3 *)&m->right, x);
    AddScaled(out, out, (const VEC3 *)&m->up, y);
    AddScaled(out, out, (const VEC3 *)&m->forward, z);
}

static __inline__ int HasFailed(Moby *self)
{
    return TimedButtonController_DidPlayerSucceed__FP4Moby(self) != 1;
}

void Lvl01TimingController_DrawClankButtFire__FP4Mobyb(Moby *self, int onlyOnSuccess)
{
    PLAYER *player = g_pActivePlayer;
    int visible;

    if (onlyOnSuccess && HasFailed(self))
        return;
    visible = 0;
    if (MOBY_GetMobyAnim__FPC4Moby(player->clank) != 0x1C || MOBY_GetMobyAnimTime__FPC4Moby(player->clank) <= 1.0f)
        visible = 1;
    if (visible) {
        const VEC3 *points = D_L02_00249E20;
        unsigned int i;

        for (i = 0; i < 2; i++) {
            FIRESMOKE_SphereEmitter emitter;

            TransformPoint(&emitter.pos, &player->base, &points[i]);
            emitter.config = D_L02_002120D8;
            emitter.velocity = D_L02_00212110;
            emitter.unk_0C = 0;
            emitter.radius = 0.01f;
            FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(D_L02_002120CC, &emitter, 2, 0.0f, 0.0f);
        }
    }
}
