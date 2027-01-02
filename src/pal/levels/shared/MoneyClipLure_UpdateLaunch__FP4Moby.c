/* MoneyClipLure_UpdateLaunch__FP4Moby -- 1544 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the thrown lure for one frame. It slides along the walls it hits; on a floor it
 * lands, stands up along the surface and starts waiting, attached to a moving floor.
 * As in the retail code, the w of the heading is set to zero and never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MoverMoby {
    char pad_00[0x70];
} MoverMoby;

typedef struct MoneyClipLure_State {
    char pad_00[0x44];
    VEC3 velocity;                          /* 0x44 */
    VEC3 pos;                               /* 0x50 */
    char pad_5C[0xC];
    MoverMoby mover;                        /* 0x68 */
    int sound;                              /* 0xD8 */
} MoneyClipLure_State;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    MoneyClipLure_State *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC4 normal;                            /* 0x00 */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int unk_00;                    /* 0x00 */
    unsigned int unk_04;                    /* 0x04 */
} SOUND_ASSET_HANDLE;

extern const SOUND_ASSET_HANDLE D_L01_003B08D8[2];
extern const VEC3 D_L01_002AD428;
extern const float D_L01_002A8D08;

extern float sqrtf(float x);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *info,
    const VEC3 *origin, const VEC3 *direction, float length, int flags, int a, int b, unsigned int c);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume,
    float pitch, int b, float dist, unsigned char c, int d);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *forward, const VEC3 *up);
extern void MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(MoverMoby *mover, Moby *moby);
extern void MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(MoverMoby *mover);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Writes the unit vector along v, unless v is almost zero. */
static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(lengthSq);

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

/* Scales a vector to unit length, unless it is almost zero. */
static __inline__ void NormalizeInPlace(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(lengthSq);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

/* Moves the lure's model to a position, shifted by the offset of its origin. */
static __inline__ void Place(Moby *moby, const VEC3 *pos)
{
    VEC3 offset;

    Copy((VEC3 *)&moby->matrix.pos, pos);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&offset, &moby->matrix, &D_L01_002AD428);
    Add((VEC3 *)&moby->matrix.pos, (VEC3 *)&moby->matrix.pos, &offset);
}

void MoneyClipLure_UpdateLaunch__FP4Moby(Moby *self)
{
    MoneyClipLure_State *state = self->state;
    VEC3 direction;
    CollSurfaceInfo info;
    float distance;
    float length;

    if (MOBY_GetMobyAnim__FPC4Moby(self) == 1 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);

    length = Length(&state->velocity);
    Scale(&direction, &state->velocity, 1.0f / length);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &state->pos, &direction,
            length, 0x828, 0, 0, 0)) {
        AddScaled(&state->pos, &state->pos, &direction, distance);
        if (info.normal.y < 0.7f) {
            float speed = Dot(&state->velocity, (VEC3 *)&info.normal);

            speed = speed <= 0.0f ? -speed : speed;
            AddScaled(&state->velocity, &state->velocity, (VEC3 *)&info.normal, speed);
        } else {
            VEC4 heading;

            self->timer = 750.0f;
            self->mode = 2;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B08D8[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B08D8[1], 1.0f, 1.0f, 1,
                1.0f, 0, 0);
            Copy((VEC3 *)&self->matrix.forward, (VEC3 *)&info.normal);
            Copy((VEC3 *)&heading, &state->velocity);
            heading.w = 0.0f;
            Cross(&self->matrix.right, &heading, &self->matrix.forward);
            self->matrix.right.w = 0.0f;
            NormalizeInPlace(&self->matrix.right);
            Cross(&self->matrix.up, &self->matrix.forward, &self->matrix.right);
            self->matrix.up.w = 0.0f;
            Place(self, &state->pos);
            if (info.type == 2)
                MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(&state->mover, info.moby);
            return;
        }
    }

    Add(&state->pos, &state->pos, &state->velocity);
    Normalize((VEC3 *)&self->matrix.up, &state->velocity);
    Negate((VEC3 *)&self->matrix.up, (VEC3 *)&self->matrix.up);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3((VEC3 *)&self->matrix.right, (VEC3 *)&self->matrix.forward,
        (VEC3 *)&self->matrix.up);
    Place(self, &state->pos);
    state->velocity.y -= D_L01_002A8D08;
    MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(&state->mover);
}
