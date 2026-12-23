/* PirateCannon_ModifyJoints__FP4Moby -- 1832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a pirate cannon towards its aim: rotates the base about the vertical,
 * plays the turning sound until it is lined up, refreshes its entry in the
 * dynamic world grid and points the two barrel joints with springs.
 * Adapted from rac-sac-decomp src/levels/shared/Lvl07Generator_Init__FP4Moby.c.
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

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct QUAT {
    float x, y, z, w;               /* 0x00 */
} QUAT;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

static __inline__ void RemoveEntry(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->cell != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->cell);
        link->cell = 0xFFFF;
    }
}

static __inline__ void RemoveStatic(WorldGridIntersectResult *link)
{
    RemoveEntry(&G_dynaGrid[link->grid], link);
}

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    RemoveStatic(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void UpdateStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
    else
        RemoveStatic(link);
}

typedef struct ANIM_Manipulator {
    char pad_00[0x14];
    QUAT rotation;                  /* 0x14 */
    char pad_24[0x10];
} ANIM_Manipulator;

typedef struct PirateCannonState {
    WorldGridIntersectResult link;  /* 0x00 */
    ANIM_Manipulator yaw;           /* 0x08 */
    ANIM_Manipulator pitch;         /* 0x3C */
    unsigned int target;            /* 0x70 */
    float yawAngle;                 /* 0x74 */
    float yawSpeed;                 /* 0x78 */
    float pitchAngle;               /* 0x7C */
    float pitchSpeed;               /* 0x80 */
    VEC2 turnSpeed;                 /* 0x84 */
    VEC3 aim;                       /* 0x8C */
    float health;                   /* 0x98 */
    int sound;                      /* 0x9C */
    unsigned char aimed;            /* 0xA0 */
} PirateCannonState;

typedef struct SpringParams {
    float accel;                    /* 0x00 */
    float decel;                    /* 0x04 */
    float maxSpeed;                 /* 0x08 */
} SpringParams;

extern VEC3 g_zeroVec3;
extern const VEC3 G_LeftVector;
extern const VEC3 G_UpVector;
extern int G_invalidSoundHandle;
extern const SpringParams D_L23_00244320;
extern const SpringParams D_L23_00244330;
extern const SpringParams D_L23_00244340;

extern float sqrtf(float x);
extern float cosf(float x);
extern float acosf(float x);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(MATRIX4 *matrix, VEC2 *speed,
    const VEC2 *dir, const SpringParams *params);
extern void GU_AccelDescelFrameCorrect_Ang__FPffT0fff(float *angle, float target, float *speed,
    float accel, float decel, float maxSpeed);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Flatten(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->z;
}

static __inline__ float FlatDot(const VEC4 *a, const VEC2 *b)
{
    return a->x * b->x + a->z * b->y;
}

static __inline__ float FlatCross(const VEC4 *a, const VEC2 *b)
{
    return a->z * b->x - a->x * b->y;
}

/* Horizontal unit vector along v, or the fallback's when v is almost vertical. */
static __inline__ void NormalizeFlat(VEC2 *out, const VEC3 *v, const VEC4 *fallback)
{
    float length2 = v->x * v->x + v->z * v->z;

    if (length2 < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->y = fallback->z;
    } else {
        float length = sqrtf(length2);
        float scale = 1.0f / length;

        out->x = scale * v->x;
        out->y = scale * v->z;
    }
}

/* Unit vector along v, or the fallback when v is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC4 *fallback)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (length2 < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float length = sqrtf(length2);
        float scale = 1.0f / length;

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

static __inline__ const float *Clamp(const float *value, const float *lo, const float *hi)
{
    return *value < *lo ? lo : (*hi < *value ? hi : value);
}

static __inline__ float ClampUnit(const float *value)
{
    float lo = 0.0f;
    float hi = 1.0f;

    return *Clamp(value, &lo, &hi);
}

static __inline__ void StopSound(int *sound)
{
    if (SOUND_IsHandleValid__FUi(*sound)) {
        SOUND_StopPositionalSound__FUib(*sound, 0);
        *sound = G_invalidSoundHandle;
    }
}

static __inline__ void SpringAngle(float *angle, float target, float *speed, const SpringParams *params)
{
    GU_AccelDescelFrameCorrect_Ang__FPffT0fff(angle, target, speed, params->accel, params->decel,
        params->maxSpeed);
}

static __inline__ void SetAxisAngle(QUAT *q, const VEC3 *axis, float angle)
{
    float half = angle * 0.5f;
    float c = cosf(half);
    float s = sqrtf(1.0f - c * c);

    if (half < 0.0f)
        s = -s;
    q->x = axis->x * s;
    q->y = axis->y * s;
    q->z = axis->z * s;
    q->w = c;
}

void PirateCannon_ModifyJoints__FP4Moby(Moby *self)
{
    PirateCannonState *state = self->state;
    const VEC4 *forward;
    VEC3 toAim;
    VEC2 flat;
    float facing;

    if (self->mode == 0) {
        StopSound(&state->sound);
        return;
    }
    if (DistanceSquared(GAMETARGET_GetTargetPos__Fv(), &self->pos) >= 65.0f * 65.0f)
        return;

    forward = &self->row[2];
    Subtract(&toAim, &state->aim, &self->pos);
    NormalizeFlat(&flat, &toAim, &self->row[2]);
    facing = FlatDot(&self->row[2], &flat);
    facing = ClampUnit(&facing);
    state->aimed = facing >= 0.99f;
    if (!state->aimed) {
        if (!SOUND_IsHandleValid__FUi(state->sound))
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xC7AA8A71,
                &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    } else {
        StopSound(&state->sound);
    }
    GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams((MATRIX4 *)self, &state->turnSpeed, &flat,
        &D_L23_00244340);
    Flatten(&state->turnSpeed, &g_zeroVec3);
    UpdateStatic(&state->link, GetCollisionAttributes(self) | 0x10);

    if (facing >= 0.7f) {
        float angle = acosf(facing);
        float side = 1.0f;

        if (FlatCross(forward, &flat) < 0.0f)
            side = -1.0f;
        SpringAngle(&state->yawAngle, angle * side, &state->yawSpeed, &D_L23_00244320);
        SetAxisAngle(&state->yaw.rotation, &G_LeftVector, state->yawAngle);
    }
    {
        VEC3 dir;

        NormalizeOr(&dir, &toAim, &self->row[2]);
        SpringAngle(&state->pitchAngle, acosf(dir.y) - 1.57079633f, &state->pitchSpeed, &D_L23_00244330);
        SetAxisAngle(&state->pitch.rotation, &G_UpVector, state->pitchAngle);
    }
}
