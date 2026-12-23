/* Level08Fan_Update__FP4Mobyf -- 2056 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spins the fan up or down with the pitch of its sound, slides it along its path, and hits and
 * carries around every moby that touches the blades.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, z;
} VEC2;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    VEC3 row[3];
} MATRIX3;

typedef struct Moby Moby;
typedef struct MobyType MobyType;

struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, int type, int strength, const VEC3 *from, const VEC3 *dir, Moby *source, float damage); /* 0x20 */
    char pad_24[0x30 - 0x24];
    unsigned int id; /* 0x30 */
};

typedef struct {
    float unk_00;
    float acceleration; /* 0x04 */
    float deceleration; /* 0x08 */
    float maxSpeed;     /* 0x0C */
} FanParams;

typedef struct {
    char pad_00[0x18];
    float speed;          /* 0x18 */
    float distance;       /* 0x1C */
    float moveSpeed;      /* 0x20 */
    VEC2 direction;       /* 0x24 */
    float pitchUp;        /* 0x2C */
    float pitchDown;      /* 0x30 */
    float pitch;          /* 0x34 */
    unsigned int soundId; /* 0x38 */
} FanState;

struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44;
    unsigned char mode; /* 0x45 */
    char pad_46[0x54 - 0x46];
    FanParams *params; /* 0x54 */
    FanState *state;   /* 0x58 */
};

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern float sqrtf(float x);
extern void Level08Fan_CheckForBlossom__FP4Moby(Moby *moby);
extern void SOUND_SetPitchScale__FUif(unsigned int handle, float scale);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);

#define ROW(m, i) ((VEC3 *)&(m)->row[i])

static __inline__ VEC3 *Axis(MATRIX3 *m, int i)
{
    return &m->row[i];
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void NormalizeTo(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / Length(v);

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.53674316e-07f)) {
        float inv = 1.0f / sqrtf(len2);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.53674316e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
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

static __inline__ void MoveXZ(VEC3 *pos, const VEC2 *direction, float distance)
{
    pos->x += direction->x * distance;
    pos->z += direction->z * distance;
}

static __inline__ float LengthXZ(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

void Level08Fan_Update__FP4Mobyf(Moby *self, float dt)
{
    FanParams *params = self->params;
    FanState *state = self->state;
    VEC3 pos;
    MATRIX3 basis;
    Moby *touched[12];
    int count;
    int i;

    if (self->mode == 2 || self->mode == 3) {
        Level08Fan_CheckForBlossom__FP4Moby(self);
    }
    if (self->mode == 0) {
        return;
    }
    if (self->mode == 1 || self->mode == 2) {
        state->speed += params->acceleration;
        if (state->speed >= params->maxSpeed) {
            state->speed = params->maxSpeed;
            self->mode = 3;
        }
        state->pitch += state->pitchUp;
        if (state->pitchUp >= 2.0f) {
            state->pitch = 2.0f;
        }
        SOUND_SetPitchScale__FUif(state->soundId, state->pitch);
    } else if (self->mode == 4) {
        state->speed -= params->deceleration;
        if (state->speed <= 0.0f) {
            state->speed = 0.0f;
            self->mode = 0;
            MOBY_StopSound__FUi(state->soundId);
        }
        state->pitch += state->pitchDown;
        if (state->pitchUp <= 0.75f) {
            state->pitch = 0.75f;
        }
        SOUND_SetPitchScale__FUif(state->soundId, state->pitch);
    }

    Copy(&pos, ROW(&self->matrix, 3));
    VEC_rotateMatrix4AroundY__FP7MATRIX4f(&self->matrix, -state->speed);
    NormalizeTo(&basis.row[0], ROW(&self->matrix, 0));
    NormalizeTo(Axis(&basis, 1), ROW(&self->matrix, 1));
    NormalizeTo(Axis(&basis, 2), ROW(&self->matrix, 2));
    if (self->mode == 1) {
        MoveXZ(&pos, &state->direction, state->moveSpeed);
        state->distance -= state->moveSpeed;
        if (state->distance <= 0.0f) {
            self->mode = 2;
        }
    }
    VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &basis);
    Set(ROW(&self->matrix, 3), pos.x, pos.y, pos.z);
    MOBY_Moved__FP4Moby(self);

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(touched, 12, ROW(&self->matrix, 3), 4.0f, 0x29, 1, 0xAE3E, 1);
    for (i = 0; i < count; i++) {
        VEC3 dir;
        VEC3 arm;
        MATRIX4 matrix;
        MobyType *type;
        float damage;
        int kind;
        int strength;

        if (touched[i] == self) {
            continue;
        }
        if (touched[i]->type->id == 0xC0078B95) {
            continue;
        }
        if (__builtin_fabsf(touched[i]->matrix.row[3].y - self->matrix.row[3].y) < 0.5f && touched[i]->type->damage != 0) {
            Sub(&dir, ROW(&touched[i]->matrix, 3), ROW(&self->matrix, 3));
            Normalize(&dir);
            type = touched[i]->type;
            damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x964628F1, 0x4A425928, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            kind = ENEMYSTATS_GetAttackType__FUiUiUib(0x964628F1, 0x4A425928, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x964628F1, 0x4A425928, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            type->damage(touched[i], kind, strength, ROW(&self->matrix, 3), &dir, self, damage);

            Sub(&arm, ROW(&touched[i]->matrix, 3), ROW(&self->matrix, 3));
            SetLengthXZ(&arm, LengthXZ(&arm) + state->speed / params->maxSpeed);
            if (touched[i]->type->id == 0x9B5CFBD6) {
                CopyMatrix(&matrix, &touched[i]->matrix);
                VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&arm, &arm, -state->speed);
                VEC_rotateMatrix4AroundY__FP7MATRIX4f(&matrix, -state->speed);
                Add(ROW(&matrix, 3), ROW(&self->matrix, 3), &arm);
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
            } else {
                VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&arm, &arm, -state->speed);
                VEC_rotateMatrix4AroundY__FP7MATRIX4f(&touched[i]->matrix, -state->speed);
                Add(ROW(&touched[i]->matrix, 3), ROW(&self->matrix, 3), &arm);
                MOBY_Moved__FP4Moby(touched[i]);
            }
        }
    }
}
