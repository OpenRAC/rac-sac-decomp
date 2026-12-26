/* GCSMEGAROCK_UpdateLaunchers__FP17GCSMEGAROCK_Actor -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the launcher doors of the rock and, while a door is open, lets its launcher
 * send out ships ahead of the rock; closes the door when the wave is all out.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX43 { VEC3 row[3]; VEC3 pos; } MATRIX43;
static __inline__ void Vec3ScaleBy(VEC3 *out, float s, const VEC3 *a) { out->x = s * a->x; out->y = s * a->y; out->z = s * a->z; }
typedef struct GCS_WaveConfig GCS_WaveConfig;

typedef struct GCSMEGAROCK_Launcher {
    const GCS_WaveConfig *wave;     /* 0x00 */
    float timer;                    /* 0x04 */
    int index;                      /* 0x08 */
    int count;                      /* 0x0C */
    int field_10;                   /* 0x10 */
} GCSMEGAROCK_Launcher;

typedef struct Door {
    float position;                 /* 0x00 */
    float speed;                    /* 0x04 */
} Door;

typedef struct DoorVolume {
    int field_00;
    VEC3 center;                    /* 0x04 */
    VEC3 extent;                    /* 0x10 */
} DoorVolume;

typedef struct GCSMEGAROCK_Actor {
    char pad_000[0x208];
    MATRIX43 world;                 /* 0x208 */
    char pad_238[0x3A0 - 0x238];
    float scale;                    /* 0x3A0 */
    char pad_3A4[0x588 - 0x3A4];
    Door doors[1];                  /* 0x588 */
    GCSMEGAROCK_Launcher launchers[2]; /* 0x590 */
} GCSMEGAROCK_Actor;

extern const DoorVolume D_L24_0025BF98[];

extern int GCSMEGAROCK_LauncherSpawn__FP20GCSMEGAROCK_LauncherPC14GCS_WaveConfigPC4VEC3N22PC8MATRIX43i(
    GCSMEGAROCK_Launcher *launcher, const GCS_WaveConfig *wave, const VEC3 *direction,
    const VEC3 *center, const VEC3 *extent, const MATRIX43 *door, int unk_04);

extern void GCSMEGAROCK_CloseLauncher__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorID(GCSMEGAROCK_Actor *self, int door);

/* Limits a value to the range from 0 to 1. */
static __inline__ float Saturate(float x) { return (x + __builtin_fabsf(x) + 2.0f - __builtin_fabsf(2.0f - (x + __builtin_fabsf(x)))) * 0.25f; }

void GCSMEGAROCK_UpdateLaunchers__FP17GCSMEGAROCK_Actor(GCSMEGAROCK_Actor *self)
{
    int i;

    for (i = 0; i < 1; i++) {
        const DoorVolume *volume = &D_L24_0025BF98[i];
        const VEC3 *center = &volume->center;
        const VEC3 *extent = &volume->extent;
        GCSMEGAROCK_Launcher *launcher = &self->launchers[i];
        const GCS_WaveConfig *wave = launcher->wave;
        Door *door = &self->doors[i];

        door->position = Saturate(door->position + door->speed);
        if (!(door->position > 0.01f) && wave != 0) {
            VEC3 direction;

            Vec3ScaleBy(&direction, 1.0f / self->scale, &self->world.row[2]);
            if (!GCSMEGAROCK_LauncherSpawn__FP20GCSMEGAROCK_LauncherPC14GCS_WaveConfigPC4VEC3N22PC8MATRIX43i(
                    launcher, wave, &direction, center, extent, &self->world, launcher->field_10))
                GCSMEGAROCK_CloseLauncher__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorID(self, i);
        }
    }
}
