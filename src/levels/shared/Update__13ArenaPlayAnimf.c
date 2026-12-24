/* Update__13ArenaPlayAnimf -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the animation of the behavior in place. When asked to, it first turns towards
 * the target, looping the turning animation until the enemy faces it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct AnimData {
    int anim;
} AnimData;

typedef struct SpringParams {
    float value[4];
} SpringParams;

typedef struct TurnParams {
    char pad_00[0xC];
    SpringParams spring; /* 0x0C */
} TurnParams;

typedef struct PlayAnimParams {
    const AnimData *anim; /* 0x00 */
    float duration;       /* 0x04 */
    unsigned char unk_08;
    unsigned char loop;       /* 0x09 */
    unsigned char faceTarget; /* 0x0A */
    const AnimData *turnAnim; /* 0x0C */
    float minCosine;          /* 0x10 */
    const TurnParams *turn;   /* 0x14 */
} PlayAnimParams;

typedef struct PlayAnimData {
    float x;             /* 0x00 */
    float z;             /* 0x04 */
    float angularSpeed;  /* 0x08 */
    float angle;         /* 0x0C */
    float timer;         /* 0x10 */
    unsigned char done;  /* 0x14 */
    unsigned char turn;  /* 0x15 */
    unsigned char faced; /* 0x16 */
} PlayAnimData;

typedef struct MobyClass {
    char pad_00[0x28];
    void (*update)(Moby *moby); /* 0x28 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info; /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC3 forward; /* 0x20 */
    float pad_2C;
    VEC3 pos; /* 0x30 */
    float pad_3C;
    MobyType *type; /* 0x40 */
};

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    PlayAnimData *data; /* 0x0C */
    Moby *moby;         /* 0x10 */
    int slowMotion;     /* 0x14 */
} ArenaStateMachine;

typedef struct ArenaPlayAnim {
    int unk_00;
    ArenaStateMachine *machine; /* 0x04 */
    char pad_08[8];
    const PlayAnimParams *params; /* 0x10 */
} ArenaPlayAnim;

extern void CountUpTimer__13ArenaBehaviorPff(ArenaPlayAnim *self, float *timer, float dt);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaPlayAnim *self, const AnimData *anim, int restart, int loop, float time);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void func_L03_155980(const SpringParams *spring, const void *slowMotion, SpringParams *out);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle, const VEC3 *dir, const SpringParams *spring);
extern void Update__13ArenaBehaviorf(ArenaPlayAnim *self, float dt);
extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Update__13ArenaPlayAnimf(ArenaPlayAnim *self, float dt)
{
    ArenaStateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    const void *slowMotion = &machine->slowMotion;
    PlayAnimData *data = machine->data;
    VEC3 *pos;
    int animDone;

    if (self->params->duration > 0.0f)
        CountUpTimer__13ArenaBehaviorPff(self, &data->timer, dt);
    animDone = MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1);
    if (animDone) {
        if (self->params->loop) {
            if (self->params->faceTarget) {
                data->faced = 0;
                if (self->params->turnAnim->anim != -1)
                    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->params->turnAnim, 0, 1, 0.0f);
            } else {
                if (self->params->anim->anim != -1)
                    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->params->anim, 0, 1, 0.0f);
            }
        } else if (self->params->faceTarget && !data->faced) {
            data->turn = 1;
        } else {
            data->done = 1;
        }
    }
    pos = &moby->pos;
    pos->x = data->x;
    pos->z = data->z;
    if (moby->type->info->update != 0)
        moby->type->info->update(moby);
    if (self->params->faceTarget && !data->faced) {
        VEC3 dir;
        SpringParams spring;

        Subtract(&dir, ENEMYTARGET_GetTargetPos__FUi(0), pos);
        Normalize(&dir);
        func_L03_155980(&self->params->turn->spring, slowMotion, &spring);
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->angularSpeed, &data->angle, &dir, &spring);
        if (dir.x * moby->forward.x + dir.z * moby->forward.z >= self->params->minCosine && animDone) {
            data->faced = 1;
            if (self->params->anim->anim != -1)
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->params->anim, 0, 1, 0.0f);
            else
                data->done = 1;
        } else if (data->turn) {
            data->turn = 0;
            if (self->params->turnAnim->anim != -1)
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->params->turnAnim, 0, 1, 0.0f);
        }
    }
    Update__13ArenaBehaviorf(self, dt);
}
