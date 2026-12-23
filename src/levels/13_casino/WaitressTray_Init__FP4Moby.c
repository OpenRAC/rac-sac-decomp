/* WaitressTray_Init__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a waitress's tray: spawns its three drinks and puts its ball physics at
 * rest.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x45];
    u8 mode;                                /* 0x45 */
    char pad_46[0x12];
    struct TrayState *state;                /* 0x58 */
} Moby;

typedef struct BALLPHYSICS_Body {
    char pad_00[0x38];
    u8 unk_38;                              /* 0x38 */
} BALLPHYSICS_Body;

typedef struct TrayState {
    Moby *drinks[4];                        /* 0x00 */
    u8 unk_10;                              /* 0x10 */
    u8 unk_11;                              /* 0x11 */
    int unk_14;                             /* 0x14 */
    char pad_18[8];
    BALLPHYSICS_Body body;                  /* 0x20 */
} TrayState;

/* The physics dispatcher shared by the trays, with its table of pairs. */
typedef struct TrayPhysics {
    char dispatcher[0x2C];                  /* 0x00 */
    u16 pairs[2];                           /* 0x2C */
} TrayPhysics;

extern TrayPhysics g_WaitressTray_physics;
extern const char D_L13_0025FA20[];
extern const VEC3 D_L13_00299670;

extern void *memset(void *dst, int value, u32 size);
extern void WaitressTray_DrinkSpawn__FP4Mobyi(Moby *self, int index);
extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(
    void *dispatcher, u16 *pairs, int a, int b, int c, int d);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
    BALLPHYSICS_Body *body, void *dispatcher, const void *config, const VEC3 *velocity, const VEC3 *up,
    float f0, float f1);

int WaitressTray_Init__FP4Moby(Moby *self)
{
    TrayState *state = self->state;
    int i;

    memset(state->drinks, 0, sizeof(state->drinks));
    state->unk_10 = 0;
    state->unk_11 = 0;
    state->unk_14 = 0;
    state->body.unk_38 = 0;
    for (i = 0; i < 3; i++) {
        WaitressTray_DrinkSpawn__FP4Mobyi(self, i);
    }
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(
        &g_WaitressTray_physics, g_WaitressTray_physics.pairs, 1, 2, 4, 8);
    {
        VEC3 velocity = {0.0f, 0.0f, 0.0f};
        VEC3 up = D_L13_00299670;

        BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
            &state->body, &g_WaitressTray_physics, D_L13_0025FA20, &velocity, &up, 0.0f, 1.0f);
    }
    return 1;
}
