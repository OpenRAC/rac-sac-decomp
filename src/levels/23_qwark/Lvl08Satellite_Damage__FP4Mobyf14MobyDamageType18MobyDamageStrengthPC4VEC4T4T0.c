/* Lvl08Satellite_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage off the satellite, flashes and shakes it, and blows it up when
 * no health is left.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SatelliteState {
    char pad_00[0x8];
    float health;                   /* 0x08 */
    unsigned char shaking;          /* 0x0C */
    signed char shakeFrames;        /* 0x0D */
} SatelliteState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    SatelliteState *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

struct VEC4;

extern char G_MobyFlash_DefaultParams[];
extern struct ApeObj *D_L23_0020C740;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
    float volume, float pitch, int positional, float a, float b, float c);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void Lvl08Satellite_Shake__FP4Moby(Moby *self);
extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color, const void *params, int force);
extern int ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const void *matrix, unsigned int type);
extern void SetVisible__6ApeObjbT1(struct ApeObj *object, int visible, int recurse);

/* A direction spread evenly over the unit sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static __inline__ float RandomRange(float min, float max)
{
    return (float)rand() * 4.656612873077393e-10f * (max - min) + min;
}

static __inline__ void MultiplyAdd(VEC3 *out, const VEC3 *base, const VEC3 *v, float scale)
{
    float x = v->x * scale;
    float y = v->y * scale;
    float z = v->z * scale;

    out->x = base->x + x;
    out->y = base->y + y;
    out->z = base->z + z;
}

int Lvl08Satellite_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type,
    int strength, const struct VEC4 *pos, const struct VEC4 *direction, Moby *source)
{
    SatelliteState *state;

    if (self->mode == 1) {
        return 0;
    }
    state = self->state;
    state->health -= damage;
    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, G_MobyFlash_DefaultParams, 0);
    Lvl08Satellite_Shake__FP4Moby(self);
    state->shakeFrames = 15;
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x67BAACE7, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    if (state->health <= 0.0f) {
        VEC3 point;

        RandomDirection(&point);
        MultiplyAdd(&point, &self->pos, &point, RandomRange(0.0f, 2.0f));
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(39, &point);
        ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(self, 0xB8B3A460);
        if (D_L23_0020C740 != 0) {
            SetVisible__6ApeObjbT1(D_L23_0020C740, 0, 0);
        }
        self->timer = 0.0f;
        self->mode = 1;
        self->flags |= 0x20;
    }
    return 0;
}
