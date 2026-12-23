/* Drink_Init__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the physics dispatcher shared by the drinks and puts the body of
 * this drink at rest.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x58];
    void *body;                             /* 0x58 */
} Moby;

extern char g_Drink_physics[];
extern char D_L13_0025E700[];
extern const VEC3 D_L13_00299670;

extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(void *dispatcher, unsigned short *storage, int first, int other, int second, int extra);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(void *body, void *dispatcher, const void *config, const VEC3 *velocity, const VEC3 *spin, float unk_a, float unk_b);

int Drink_Init__FP4Moby(Moby *self)
{
    void *body = self->body;

    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(g_Drink_physics, (unsigned short *)(g_Drink_physics + 0x2C), 8, 2, 4, 8);
    {
        VEC3 velocity = { 0.0f, 0.0f, 0.0f };
        VEC3 spin = D_L13_00299670;

        BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(body, g_Drink_physics, D_L13_0025E700, &velocity, &spin, 0.0f, 1.0f);
    }
    return 1;
}
