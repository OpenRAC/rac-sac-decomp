/* FlameThrowerPenFireball_Update__FP4Mobyf -- 1744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a fireball of the flamethrower pen: it burns and damages the mobys it
 * touches and is destroyed on a hit or after 0.6 seconds, otherwise it flies
 * on and emits its flame and smoke particles. As in the retail code, the hit
 * loop fills a target position that is never read and tests again whether the
 * fireball is done, the default damage mode does the same as modes 0 and 1, and
 * the flame particle is scaled twice while the smoke particle is not scaled.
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

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;

typedef int (*HitFn)(float amount, Moby *target, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct FireballVars {
    float speed;                    /* 0x00 */
    float flameCount;               /* 0x04 */
    float coreCount;                /* 0x08 */
    float frontCount;               /* 0x0C */
    float trailCount;               /* 0x10 */
    float scale;                    /* 0x14 */
} FireballVars;

struct Moby {
    char pad_00[0x10];
    VEC4 forward;                   /* 0x10 */
    VEC4 velocity;                  /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    FireballVars *vars;             /* 0x58 */
    char pad_5C[0x14];
    float age;                      /* 0x70 */
};

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct DustParticle {
    float size[4];                  /* 0x00 */
    int field_10[10];               /* 0x10 */
} DustParticle;

typedef struct DUST_ConeEmitter {
    char pad_00[0x24];
    VEC3 pos;                       /* 0x24 */
    char pad_30[0xC];
    DustParticle *particle;         /* 0x3C */
    char pad_40[0xC];
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

typedef struct ParticleSystem {
    int id;                         /* 0x00 */
} ParticleSystem;

extern DamageInfo g_weaponstats_damageInfo[];
extern PLAYER *g_pActivePlayer;
extern const MobyFlameConfig D_L01_002ABEA0;
extern const MobyFlameEffect D_L01_0026CEC0;
extern const DustParticle D_L01_002ABE30;
extern const DustParticle D_L01_002ABE68;
extern ParticleSystem D_L01_0026B890;
extern ParticleSystem D_L01_0026B894;
extern DUST_ConeEmitter D_L01_0026B898;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *center, float radius, int required, int any, int excluded,
    int category);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *target, const MobyFlameConfig *config, float damage, unsigned int gadget, PLAYER *player,
    int strength, int flag, const MobyFlameEffect *effect, const VEC3 *pos);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int id, const DUST_ConeEmitter *emitter, int count,
                                                    float start, float step);
extern float floorf(float x);

static __inline__ VEC4 *SetPoint(VEC4 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = 1.0f;
    return d;
}

static __inline__ VEC4 *SetVector(VEC4 *d, const VEC4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = 0.0f;
    return d;
}

static __inline__ void Set(VEC3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled(VEC3 *d, const VEC4 *v, float scale)
{
    d->x += v->x * scale;
    d->y += v->y * scale;
    d->z += v->z * scale;
}

static __inline__ int DispatchHit(Moby *target, int index, VEC4 *pos, VEC4 *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *info;
    float amount;

    type = target->type;
    if (type->hit == 0)
        return -1;
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 0:
    case 1:
        amount = info->value;
        break;
    case 2:
        amount = info->value * 0.5f;
        break;
    default:
        amount = info->value;
        break;
    }
    return type->hit(amount, target, info->type, info->strength, pos, dir, source);
}

/* Sets a moby on fire with the damage of a weapon table entry. */
static __inline__ void Burn(Moby *target, int index, unsigned int gadget, PLAYER *player)
{
    const DamageInfo *info = &g_weaponstats_damageInfo[index];

    MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
        target, &D_L01_002ABEA0, info->value, gadget, player, info->strength, 1,
        &D_L01_0026CEC0, 0);
}

/* Emits the whole particles due this frame and keeps the fraction. */
static __inline__ void EmitAtRate(int id, const DUST_ConeEmitter *emitter, float *count, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float old = *count;
    float total = old + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(id, emitter, (int)whole, (1.0f - old) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

static __inline__ void ScaleParticle(DustParticle *particle, const FireballVars *vars)
{
    particle->size[0] *= vars->scale;
    particle->size[1] *= vars->scale;
    particle->size[2] *= vars->scale;
    particle->size[3] *= vars->scale;
}

void FlameThrowerPenFireball_Update__FP4Mobyf(Moby *self, float dt)
{
    FireballVars *vars = self->vars;
    int done;

    self->age += dt;
    done = self->age >= 0.6f;
    if (!done) {
        Moby *hits[32];
        int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            hits, 32, &self->pos, vars->scale * 0.6f, 0x29, 1, 2, 1);

        if (count != 0) {
            int i;

            for (i = 0; i < count; i++) {
                VEC4 target;

                Copy((VEC3 *)&target, &hits[i]->pos);
                target.w = 1.0f;
                if (!done) {
                    int index = GADGET_GetData__FUi(0xF)->level + 0xF8;
                    VEC4 pos;
                    VEC4 dir;
                    Moby *hit = hits[i];
                    VEC4 *at = SetPoint(&pos, &self->pos);

                    SetVector(&dir, &self->velocity);
                    DispatchHit(hit, index, at, &dir, self);
                    Burn(hits[i], GADGET_GetData__FUi(0xF)->level + 0xF8, 0xF, g_pActivePlayer);
                }
            }
            if (self->age > 0.55f)
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &self->pos);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }
    if (done) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    AddScaled(&self->pos, &self->velocity, vars->speed);
    {
        DustParticle flame = D_L01_002ABE30;
        DustParticle smoke;

        ScaleParticle(&flame, vars);
        smoke = D_L01_002ABE68;
        ScaleParticle(&flame, vars);

        D_L01_0026B898.parent = self;
        Set(&D_L01_0026B898.pos, 0.0f, 0.0f, 0.0f);
        D_L01_0026B898.particle = &flame;
        EmitAtRate(D_L01_0026B890.id, &D_L01_0026B898, &vars->flameCount, 0.5f);

        Set(&D_L01_0026B898.pos, 0.0f, 0.0f, 0.0f);
        D_L01_0026B898.particle = &flame;
        EmitAtRate(D_L01_0026B894.id, &D_L01_0026B898, &vars->coreCount, 0.25f);

        AddScaled(&D_L01_0026B898.pos, &self->forward, 0.1f);
        D_L01_0026B898.particle = &smoke;
        EmitAtRate(D_L01_0026B890.id, &D_L01_0026B898, &vars->frontCount, 0.5f);

        D_L01_0026B898.parent = 0;
        Copy(&D_L01_0026B898.pos, &self->pos);
        D_L01_0026B898.particle = &smoke;
        EmitAtRate(D_L01_0026B890.id, &D_L01_0026B898, &vars->trailCount, 1.0f);
    }
}
