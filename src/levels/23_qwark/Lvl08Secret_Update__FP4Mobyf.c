/* Lvl08Secret_Update__FP4Mobyf -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Launches Qwark in an arc towards the secret once he enters its trigger; the
 * arc peaks ten units above the target.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SecretParams {
    struct Trigger *trigger;        /* 0x00 */
} SecretParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xA];
    unsigned char launched;         /* 0x46 */
    char pad_47[0xD];
    SecretParams *params;           /* 0x54 */
} Moby;

typedef struct QWARK {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} QWARK;

extern QWARK *g_pActivePlayer;
extern float g_qwark_jump_gravity;

extern float sqrtf(float x);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern void QWARK_Launch__FP5QWARKPC4VEC3T1(QWARK *qwark, const VEC3 *velocity, const VEC3 *direction);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Lvl08Secret_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    SecretParams *params = self->params;

    if (self->launched == 0 && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
        QWARK *qwark = g_pActivePlayer;
        float gravity = g_qwark_jump_gravity;
        VEC3 velocity;
        VEC3 delta;
        float rise;
        float fall;
        float rate;

        Subtract(&delta, &self->pos, &qwark->pos);
        rise = sqrtf(2.0f * (delta.y + 10.0f) / gravity);
        fall = sqrtf(20.0f / gravity);
        rate = 1.0f / (rise + fall);
        velocity.x = rate * delta.x;
        velocity.y = gravity * rise;
        velocity.z = rate * delta.z;
        QWARK_Launch__FP5QWARKPC4VEC3T1(qwark, &velocity, 0);
        self->launched = 1;
    }
}
