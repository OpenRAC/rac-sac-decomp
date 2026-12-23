/* ThrowTie_UpdateBounce__FP4MobyP15ThrowTieContentP6PLAYER -- 1240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the flying tie against the world: damages the object it touches,
 * splits off a new tie when some are left, and bounces off the surface.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    struct Moby *moby;              /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef int (*HitFn)(float damage, struct Moby *target, int a, int b, const VEC4 *pos,
    const VEC4 *dir, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
    char pad_24[0xC];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct ThrowTieContent {
    char pad_000[0x10C];
    float radius;                   /* 0x10C */
    char pad_110[0x3C];
    VEC3 velocity;                  /* 0x14C */
    struct Moby *target;            /* 0x158 */
    struct Moby *hits[5];           /* 0x15C */
    struct Moby *lastHit;           /* 0x170 */
    char pad_174[0x54];
    float damageLevel;              /* 0x1C8 */
    char pad_1CC[0xD];
    unsigned char hitsDone;         /* 0x1D9 */
    unsigned char maxHits;          /* 0x1DA */
    char pad_1DB[1];
    unsigned char splitsLeft;       /* 0x1DC */
    unsigned char generation;       /* 0x1DD */
    unsigned char hitIndex;         /* 0x1DE */
    char pad_1DF[1];
    unsigned char level;            /* 0x1E0 */
} ThrowTieContent;

typedef struct TargetParams {
    char pad_00[0xD];
    unsigned char unk_0D;           /* 0x0D */
} TargetParams;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float field_3C;                 /* 0x3C */
    MobyType *type;                 /* 0x40 */
    char pad_44[1];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    TargetParams *params;           /* 0x54 */
    ThrowTieContent *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

typedef struct PLAYER PLAYER;

extern DamageInfo g_weaponstats_damageInfo[];
extern const VEC3 G_UpVector;
extern const char D_L01_002A9E60[];

extern int rand(void);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *p0, VEC3 *p1, VEC3 *p2, VEC3 *p3, float *p4, CollSurfaceInfo *info, const VEC3 *centre,
    float radius, int a, int b, int c, unsigned int d, int e);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget,
    Moby *moby, int result);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *m, int n);
extern void ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3(PLAYER *player, Moby *self,
    const VEC3 *velocity, int b, VEC3 *out);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void ThrowTie_Finished__FP4Moby(Moby *self);
extern int ThrowTie_Bounce__FP4MobyPC4VEC3(Moby *self, const VEC3 *normal);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void MoveVec3(VEC3 *out, const VEC3 *in)
{
    SetVec3(out, in->x, in->y, in->z);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    SetVec3(out, a->x + b->x * scale, a->y + b->y * scale, a->z + b->z * scale);
}

static __inline__ void EmitBurst(Moby *self, const ThrowTieContent *state)
{
    if (state->level >= 3)
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2B, &self->pos);
    else
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0xE, &self->pos);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ int TakeHitSlot(ThrowTieContent *state)
{
    int next = state->hitIndex;
    int slot = next++;

    state->hitIndex = next;
    return slot;
}

static __inline__ int DispatchHit(Moby *target, unsigned int index, float scale, const VEC4 *pos,
    const VEC4 *dir, Moby *source)
{
    DamageInfo *damage = &g_weaponstats_damageInfo[index];
    float value = damage->value * scale;

    if (target->type->hit == 0)
        return -1;
    return target->type->hit(value, target, damage->a, damage->b, pos, dir, source);
}

void ThrowTie_UpdateBounce__FP4MobyP15ThrowTieContentP6PLAYER(Moby *self, ThrowTieContent *state,
    PLAYER *player)
{
    VEC3 contact;
    VEC3 centre;
    VEC3 unused0;
    VEC3 unused1;
    CollSurfaceInfo info;
    float distance;
    int bounce = 0;
    int early = self->timer <= 0.25f;

    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(&centre,
            &contact, &unused0, &unused1, &distance, &info, &self->pos, early ? state->radius : 0.3f,
            0x28, 0, 0, 0, 1)) {
        bounce = 1;
        if (info.type == 2 && info.moby->type->hit != 0) {
            Moby *target = info.moby;

            if (target == state->lastHit) {
                bounce = 0;
            } else {
                VEC4 hitPos;
                int result;
                unsigned int index = (unsigned int)state->damageLevel + 0x108;

                CopyVec3((VEC3 *)&hitPos, &state->velocity);
                hitPos.w = 1.0f;
                result = DispatchHit(target, index, 1.0f / (1 << state->generation), &hitPos, 0, self);
                if (target->type->id == 0xFC740AA3 && target->params->unk_0D) {
                    EmitBurst(self, state);
                    ThrowTie_Finished__FP4Moby(self);
                    return;
                }
                GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(player, 0xB, target, result);
                if (result == 3 && !HUDHELP_WasShown__Fi(-0x18C)
                    && rand() * 4.65661287e-10f < 0.05f)
                    SHOW_HELP(D_L01_002A9E60, -0x18C);
                state->hits[TakeHitSlot(state)] = target;
                state->lastHit = target;
                if (state->hitIndex >= 5)
                    state->hitIndex = 0;
                if (state->splitsLeft) {
                    Moby *split = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x422D8F0B, 0x422D8F0B,
                        (MATRIX4 *)self, 0);

                    if (split != 0) {
                        ThrowTieContent *splitState;

                        split->mode = 1;
                        ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3(player, split,
                            &state->velocity, 1, 0);
                        splitState = split->state;
                        state->splitsLeft--;
                        splitState->generation = state->generation + 1;
                        splitState->splitsLeft = state->splitsLeft;
                        CopyMatrix((MATRIX4 *)split, (MATRIX4 *)self);
                    }
                    state->hitsDone = 0;
                } else if (++state->hitsDone >= state->maxHits) {
                    EmitBurst(self, state);
                    ThrowTie_Finished__FP4Moby(self);
                    return;
                }
            }
        } else {
            if (early) {
                bounce = 0;
                AddScaled(&self->pos, &contact, &info.normal, state->radius);
            }
            state->lastHit = 0;
        }
    } else if (state->target != 0 && (state->target->flags & 9) != 1) {
        bounce = 1;
        MoveVec3(&info.normal, &G_UpVector);
        MoveVec3(&centre, &self->pos);
    }
    if (bounce) {
        MoveVec3(&self->pos, &centre);
        ThrowTie_Bounce__FP4MobyPC4VEC3(self, &info.normal);
    }
}
