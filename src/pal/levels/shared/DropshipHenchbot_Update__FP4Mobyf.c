/* DropshipHenchbot_Update__FP4Mobyf -- 792 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets a henchbot dropped from a ship fall and tumble along its flight path. It
 * explodes with some damage around it on the first thing it hits, or when its
 * time runs out.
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

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct SOUND_ASSET_HANDLE;
struct Moby;

typedef struct DropshipHenchbotState {
    struct Moby *dropship;          /* 0x00 */
    VEC3 velocity;                  /* 0x04 */
} DropshipHenchbotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    DropshipHenchbotState *state;   /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y,
                                                              float z);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos,
                                                                   int *section, Moby **vehicle);
extern void DropshipHenchbot_Ignore__FP4Mobyb(Moby *moby, int ignore);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *distance, CollSurfaceInfo *info, const VEC3 *origin, const VEC3 *direction, float length,
    int flags, int a, int b, unsigned int sections);
extern float VehicleEnemy_GetDamageModifier__Fv(void);
extern void
GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int id, unsigned int flags,
    unsigned int targets, int type, int strength, unsigned int extra);
extern void DropshipHenchbot_Explode__FP4Moby(Moby *moby);
extern const struct SOUND_ASSET_HANDLE *EnemyDropship_GetSound__F18EnemyDropshipSound(int sound);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const struct SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a,
    float b, float c, float d);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

/* Splits a vector into its direction and its length. */
static __inline__ float GetDirection(VEC3 *out, const VEC3 *v)
{
    float len2;
    float length;
    float inv;

    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    len2 = out->x * out->x + out->y * out->y + out->z * out->z;
    if (len2 < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(len2);
    inv = 1.0f / length;
    out->x = out->x * inv;
    out->y = out->y * inv;
    out->z = out->z * inv;
    return length;
}

void DropshipHenchbot_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    DropshipHenchbotState *state = self->state;
    VEC3 *forward = (VEC3 *)&self->matrix.forward;
    CollSurfaceInfo info;
    VEC3 origin;
    VEC3 direction;
    int section;
    float distance;
    float length;
    unsigned int sections;

    state->velocity.y -= 8.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
    Scale(forward, 1.0f / Length(&state->velocity), &state->velocity);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&self->matrix.right, (VEC3 *)&self->matrix.up,
                                       forward);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 0.5f, 0.5f, 0.5f);
    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&origin, (VEC3 *)&self->matrix.pos, &section, 0);
    sections = 1 << section;
    length = GetDirection(&direction, &state->velocity);
    DropshipHenchbot_Ignore__FP4Mobyb(state->dropship, 1);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &info, &origin, &direction, length, 0x38, 0, 0, sections)) {
        GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
            (VEC3 *)&self->matrix.pos, 0.5f, VehicleEnemy_GetDamageModifier__Fv() * 5.0f, self, 0x29, 1, 0xAE3E, 0, 2, 0);
        DropshipHenchbot_Explode__FP4Moby(self);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            EnemyDropship_GetSound__F18EnemyDropshipSound(2), (VEC3 *)&self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        DropshipHenchbot_Ignore__FP4Mobyb(state->dropship, 0);
    } else {
        DropshipHenchbot_Ignore__FP4Mobyb(state->dropship, 0);
        Add((VEC3 *)&self->matrix.pos, &state->velocity);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f)
            DropshipHenchbot_Explode__FP4Moby(self);
    }
}
