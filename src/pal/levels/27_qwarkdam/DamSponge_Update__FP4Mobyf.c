/* DamSponge_Update__FP4Mobyf -- 2472 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame state machine of the dam sponge: grow in, walk to a leak and plug
 * it, chase and attack a target, or shrink away and destroy itself.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

struct Navigate;
struct NavigateParams;
struct SOUND_ASSET_HANDLE {
    char pad_00[8];
};

struct MobyClassEntry {
    char pad_00[0x20];
    int hash;           /* 0x20 */
    char pad_24[0x10];
};

struct MobyClassInfo {
    char pad_00[4];
    struct MobyClassEntry *entries; /* 0x04 */
};

struct Moby {
    VEC4 m[3];                  /* 0x00 */
    VEC4 pos;                   /* 0x30 */
    struct MobyClassInfo *info; /* 0x40 */
    unsigned char entry;        /* 0x44 */
    unsigned char state;        /* 0x45 */
    unsigned char substate;     /* 0x46 */
    char pad_47[0x11];
    struct DamSpongeVars *vars; /* 0x58 */
    char pad_5c[0x14];
    float timer;                /* 0x70 */
};

struct DamSpongeVars {
    char pad_00[0x18];
    char nav[0x3C];             /* 0x18 */
    struct Moby *target;        /* 0x54 */
    struct Moby *leak;          /* 0x58 */
    float scale;                /* 0x5C */
    float attackTime;           /* 0x60 */
};

extern float G_yClampDist;
extern struct NavigateParams D_L27_00242A90;
extern struct SOUND_ASSET_HANDLE D_L27_00341030[];
extern struct SOUND_ASSET_HANDLE D_L27_00341038;

int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *nav, const VEC3 *pos, int b);
int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(struct Navigate *nav, struct Moby *moby,
                                                               const struct NavigateParams *params,
                                                               unsigned int flags, float dist);
void DamSponge_Moved__FP4Moby(struct Moby *self);
void SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const struct SOUND_ASSET_HANDLE *h,
                                                                       const VEC3 *pos, float a, float b,
                                                                       int c, float d, float e, float f);
void DamController_AlertPluggingLeak__FP4MobyT0(struct Moby *controller, struct Moby *self);
void DamLeak_Plug__FP4MobyT0(struct Moby *leak, struct Moby *self);
void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float c);
float MOBY_GetMobyAnimTime__FPC4Moby(const struct Moby *moby);
int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int b);
void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int a, int b, int c);
void DamSpongeAttack_Spawn__FPC4VEC4(const VEC4 *pos);

static __inline__ float SmoothLerp(const float *a, const float *b, float t)
{
    float t2;

    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    t2 = t * t;
    return (*b - *a) * (t2 * -2.0f * t + t2 * 3.0f) + *a;
}

static __inline__ void VecSmoothLerp(VEC4 *out, const VEC3 *a, const VEC4 *b, float t)
{
    out->x = SmoothLerp(&a->x, &b->x, t);
    out->y = SmoothLerp(&a->y, &b->y, t);
    out->z = SmoothLerp(&a->z, &b->z, t);
}

static __inline__ void ScaleVec(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void SetScale(struct Moby *self, struct DamSpongeVars *vars, float scale)
{
    float s = scale / vars->scale;

    ScaleVec(&self->m[0], s);
    ScaleVec(&self->m[1], s);
    ScaleVec(&self->m[2], s);
    vars->scale = scale;
}

static __inline__ void GetPlugPos(VEC3 *out, struct Moby *leak)
{
    out->x = leak->pos.x + leak->m[2].x * 3.0f;
    out->z = leak->pos.z + leak->m[2].z * 3.0f;
    out->y = 5.0f;
}

void DamSponge_Update__FP4Mobyf(struct Moby *self, float dt)
{
    struct DamSpongeVars *vars;
    unsigned char state;
    VEC3 pos;
    int hash;
    int idx;
    int done;

    state = self->state;
    vars = self->vars;
    if (state == 0) {
        self->timer += 1.0f / (0.75f * 25.0f);
        if (1.0f <= self->timer) {
            SetScale(self, vars, 1.0f);
            if (vars->leak != 0) {
                GetPlugPos(&pos, vars->leak);
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b((struct Navigate *)vars->nav, &pos, 1);
                self->state = 2;
            } else {
                self->state = 1;
            }
        } else {
            float from = 0.25f;
            float to = 1.0f;

            SetScale(self, vars, SmoothLerp(&from, &to, self->timer));
        }
    } else if (state == 2) {
        if (self->substate == 0) {
            done = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif((struct Navigate *)vars->nav, self,
                                                                              &D_L27_00242A90, 4, G_yClampDist);
            DamSponge_Moved__FP4Moby(self);
            if (done == 0) {
                hash = self->info->entries[self->entry].hash;
                idx = 9;
                if (hash == 0x401A68B6) {
                    idx = 4;
                } else if (hash == 0x68BF9519) {
                    idx = 8;
                } else if (hash == (int)0xC2E098B3) {
                    idx = 6;
                }
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L27_00341030[idx],
                                                                                 (VEC3 *)&self->pos, 1.0f, 1.0f,
                                                                                 1, 1.0f, 1.0f, 1.0f);
                DamController_AlertPluggingLeak__FP4MobyT0(vars->leak, self);
                self->timer = 0.0f;
                self->substate = 1;
            }
        } else if (self->substate == 1) {
            self->timer += 2.0f * (1.0f / 25.0f);
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            GetPlugPos(&pos, vars->leak);
            VecSmoothLerp(&self->pos, &pos, &vars->leak->pos, self->timer);
            SetScale(self, vars, self->timer * -0.99f + 1.0f);
            if (1.0f <= self->timer) {
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L27_00341038,
                                                                                 (VEC3 *)&self->pos, 1.0f, 1.0f,
                                                                                 1, 1.0f, 1.0f, 1.0f);
                DamLeak_Plug__FP4MobyT0(vars->leak, self);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
    } else if (state == 1) {
        vars->attackTime -= 1.0f / 25.0f;
        if (vars->attackTime <= 0.0f) {
            self->timer = 0.0f;
            self->state = 3;
        } else if (vars->target != 0) {
            if (self->substate == 0) {
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b((struct Navigate *)vars->nav, (VEC3 *)&vars->target->pos, 1);
                Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif((struct Navigate *)vars->nav, self,
                                                                           &D_L27_00242A90, 4, G_yClampDist);
                DamSponge_Moved__FP4Moby(self);
                if ((vars->target->pos.x - self->pos.x) * (vars->target->pos.x - self->pos.x) +
                        (vars->target->pos.z - self->pos.z) * (vars->target->pos.z - self->pos.z) <= 9.0f) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
                    self->substate = 1;
                    self->timer = 0.0f;
                }
            } else if (self->substate == 1) {
                if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 0.53333336f) {
                    hash = self->info->entries[self->entry].hash;
                    idx = 9;
                    if (hash == 0x401A68B6) {
                        idx = 3;
                    } else if (hash == 0x68BF9519) {
                        idx = 7;
                    } else if (hash == (int)0xC2E098B3) {
                        idx = 5;
                    }
                    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L27_00341030[idx],
                                                                                     (VEC3 *)&self->pos, 1.0f, 1.0f,
                                                                                     1, 1.0f, 1.0f, 1.0f);
                    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L27_00341030[0],
                                                                                     (VEC3 *)&self->pos, 1.0f, 1.0f,
                                                                                     1, 1.0f, 1.0f, 1.0f);
                    DamSpongeAttack_Spawn__FPC4VEC4(&self->pos);
                    self->substate = 2;
                }
            } else if (self->substate == 2) {
                self->timer += 1.0f / 25.0f;
                if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1) && 2.0f <= self->timer) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
                    self->substate = 0;
                }
            }
        }
    } else if (state == 3) {
        self->timer += 1.0f / 25.0f;
        if (1.0f <= self->timer) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else {
            float from = 1.0f;
            float to = 0.01f;

            SetScale(self, vars, SmoothLerp(&from, &to, self->timer));
        }
    }
}
