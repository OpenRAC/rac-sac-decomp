/* GCSMEGAROCK_CloseLauncher__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorID -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts closing one launcher door, stops its launcher and plays the door sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCSMEGAROCK_Launcher {
    int words[5];
} GCSMEGAROCK_Launcher;

typedef struct Door {
    float position;                         /* 0x00 */
    float speed;                            /* 0x04 */
} Door;

typedef struct GCSMEGAROCK_Actor {
    char pad_000[0x22C];
    VEC3 pos;                               /* 0x22C */
    char pad_238[0x588 - 0x238];
    Door doors[1];                          /* 0x588 */
    GCSMEGAROCK_Launcher launchers[2];      /* 0x590 */
} GCSMEGAROCK_Actor;

extern void GCSMEGAROCK_LauncherStop__FP20GCSMEGAROCK_Launcher(GCSMEGAROCK_Launcher *launcher);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, void *handle, int loop, int force);

void GCSMEGAROCK_CloseLauncher__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorID(GCSMEGAROCK_Actor *self, int door)
{
    self->doors[door].speed = 1.0f / 50.0f;
    GCSMEGAROCK_LauncherStop__FP20GCSMEGAROCK_Launcher(&self->launchers[door]);
    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(0x13, &self->pos, 0, 0, 0);
}
