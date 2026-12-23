/* Drink_Throw__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a drink: its body starts with a random direction in a cone around
 * the throw axis.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    void *body;                             /* 0x58 */
} Moby;

extern char g_Drink_physics[];
extern char D_L13_0025E700[];
extern const VEC3 D_L13_00299670;
extern const VEC3 D_L13_0029D940;

extern int rand(void);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis, float cosine, float turn);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(void *body, void *dispatcher, const void *config, const VEC3 *velocity, const VEC3 *spin, float unk_a, float unk_b);

static __inline__ void RotateRandom(VEC3 *out, const VEC3 *axis, float low, float high)
{
    float cosine = rand();
    float turn = rand();

    MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(out, axis, cosine * (1.0f / 2147483648.0f) * (high - low) + low, turn * (6.28318548f / 2147483648.0f) - 3.14159274f);
}

void Drink_Throw__FP4Moby(Moby *self)
{
    void *body = self->body;
    VEC3 velocity;

    self->mode = 1;
    RotateRandom(&velocity, &D_L13_0029D940, 0.1f, 1.0f);
    {
        VEC3 spin = D_L13_00299670;

        BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(body, g_Drink_physics, D_L13_0025E700, &velocity, &spin, 0.0f, 1.0f);
    }
}
