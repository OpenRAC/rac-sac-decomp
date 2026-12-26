/* Mine_UpdateBurning__FP4Moby -- 1592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the burning remains of a mine: ends them when their time is over, moves four smoke
 * trails between random points around the mine, emits dust on both sides of each trail, and
 * damages the creatures near it. The retail code stores the height of a trail's direction before
 * it sets it to zero, and stores the finished direction and the turned side vector on the stack
 * without reading them again.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER PLAYER;

typedef struct MineState {
    char pad_00[0x40];
    unsigned int level;
    char pad_44[0xFC];
    VEC3 starts[4];
    VEC3 targets[4];
    float progress[4];
    float leftCounts[4];
    float rightCounts[4];
    unsigned int sound;
} MineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;
    char pad_3C[0x1C];
    MineState *state;
    char pad_5C[0x14];
    float lifeTime;
} Moby;

typedef struct DUST_ConeEmitter {
    VEC3 forward;
    VEC3 up;
    VEC3 right;
    VEC3 pos;
} DUST_ConeEmitter;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern DUST_ConeEmitter D_L03_00295CE8;
extern int D_L03_00295CA8;

extern int rand(void);
extern float floorf(float x);
extern float sqrtf(float x);
extern void MOBY_StopSound__FUi(unsigned int sound);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float first, float step);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
    const VEC3 *center, float radius, int damageId, Moby *source, PLAYER *player, unsigned int gadget,
    int formFlags, int typeFlags, int ignoreFlags, const VEC3 *direction, unsigned char *hit);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaledTo(VEC3 *v, const VEC3 *d, float scale)
{
    v->x += d->x * scale;
    v->y += d->y * scale;
    v->z += d->z * scale;
}

static __inline__ void SubtractScaledFrom(VEC3 *v, const VEC3 *d, float scale)
{
    v->x -= d->x * scale;
    v->y -= d->y * scale;
    v->z -= d->z * scale;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

/* Scales a vector that lies in the horizontal plane to a length of one. */
static __inline__ void NormalizeXZ(VEC3 *v)
{
    float length = Sqrt(v->x * v->x + v->z * v->z);
    float scale = 1.0f / length;

    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ int RandomInt(int n)
{
    return rand() % n;
}

/* Brings a value that left the range around the center back in from the other side. */
static __inline__ void Wrap(float *value, float center, float range)
{
    float low = center - range;
    float high = center + range;

    if (*value < low) {
        *value = high - (low - *value);
    } else if (*value > high) {
        *value = low + (*value - high);
    }
}

static __inline__ void SetAxes(VEC3 *forward, VEC3 *right, VEC3 *up, const VEC3 *newForward, const VEC3 *newRight, const VEC3 *newUp)
{
    Copy(forward, newForward);
    Copy(right, newRight);
    Copy(up, newUp);
}

/* Emits the whole particles that are due and keeps the fraction for the next frame. */
static __inline__ void EmitDust(int system, const DUST_ConeEmitter *emitter, float *start, float rate, float step, float minimum)
{
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > minimum) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int) count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

void Mine_UpdateBurning__FP4Moby(Moby *moby)
{
    MineState *state = moby->state;
    unsigned int i;

    moby->lifeTime -= 1.0f;
    if (moby->lifeTime <= 0.0f) {
        MOBY_StopSound__FUi(state->sound);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    for (i = 0; i < 4; i++) {
        VEC3 *start = &state->starts[i];
        VEC3 *target = &state->targets[i];
        float t = state->progress[i];

        state->progress[i] = t + 0.5f;
        if (t > 1.0f) {
            Copy(start, target);
            switch (RandomInt(4)) {
            case 0:
                AddScaledTo(target, &G_LeftVector, 0.6f);
                break;
            case 1:
                SubtractScaledFrom(target, &G_LeftVector, 0.6f);
                break;
            case 2:
                AddScaledTo(target, &G_AtVector, 0.6f);
                break;
            case 3:
                SubtractScaledFrom(target, &G_AtVector, 0.6f);
                break;
            }
            state->progress[i] = 0.0f;
            Wrap(&target->x, moby->pos.x, 2.25f);
            Wrap(&target->z, moby->pos.z, 2.25f);
        } else {
            VEC3 pos;
            VEC3 right;
            VEC3 dir;
            PLAYER *player;

            Lerp(&pos, start, target, t);
            Copy(&D_L03_00295CE8.pos, &pos);
            Subtract(&dir, target, start);
            dir.y = 0.0f;
            NormalizeXZ(&dir);
            Cross(&right, &dir, &G_UpVector);
            SetAxes(&D_L03_00295CE8.forward, &D_L03_00295CE8.right, &D_L03_00295CE8.up, &dir, &right, &G_UpVector);
            EmitDust(D_L03_00295CA8, &D_L03_00295CE8, &state->leftCounts[i], 0.5f, 2.0f, 0.0f);

            Negate(&right);
            Copy(&D_L03_00295CE8.right, &right);
            EmitDust(D_L03_00295CA8, &D_L03_00295CE8, &state->rightCounts[i], 0.5f, 2.0f, 0.0f);

            player = g_pActivePlayer;
            WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
                &pos, 1.5f, state->level + 0x91, moby, player, 9, 0x129, 0x101, 0x36, 0, 0);
        }
    }
}
