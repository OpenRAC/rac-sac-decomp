/* Arena4Trash_Init__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives a piece of trash its lifetime and its colour, sets up the shared ball physics
 * dispatcher and resets the body of the trash with no velocity.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct BALLPHYSICS_Dispatcher {
    char pad_00[0x2C];
    unsigned short slots[1];        /* 0x2C */
} BALLPHYSICS_Dispatcher;

typedef struct BALLPHYSICS_Config {
    float unk_00;                   /* 0x00 */
    float spinDamping;              /* 0x04 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;            /* 0x00 */
    char pad_01[0xF];
    VEC3 axis;                      /* 0x10 */
    float sine;                     /* 0x1C */
    float cosine;                   /* 0x20 */
} BALLPHYSICS_Body;

typedef struct Moby {
    char pad_00[0x58];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    unsigned int color;             /* 0x68 */
    char pad_6C[4];
    float timer;                    /* 0x70 */
} Moby;

extern BALLPHYSICS_Dispatcher g_a4Trash_physics;
extern const BALLPHYSICS_Config D_L03_00294A10;
extern const VEC3 D_L03_002CFC88;

extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(
    BALLPHYSICS_Dispatcher *dispatcher, unsigned short *slots, int a, int b, int c, int d);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
    BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, const BALLPHYSICS_Config *config,
    const VEC3 *velocity, const VEC3 *axis, float sine, float cosine);

int Arena4Trash_Init__FP4Moby(Moby *self)
{
    BALLPHYSICS_Body *body = self->state;

    self->timer = 250.0f;
    self->color = 0xFFFFFFFF;
    self->flags |= 0x80;
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(&g_a4Trash_physics, g_a4Trash_physics.slots,
                                                                   8, 3, 4, 8);
    {
        VEC3 velocity = {0.0f, 0.0f, 0.0f};
        VEC3 axis = D_L03_002CFC88;

        BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
            body, &g_a4Trash_physics, &D_L03_00294A10, &velocity, &axis, 0.0f, 1.0f);
    }
    return 1;
}
