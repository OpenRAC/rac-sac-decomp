/* Lvl03DanceController_BeginAnimeWoosh__Fv -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the anime woosh once: gives it Clank, the Countess and the visible roses to
 * draw, then sends out six groups of music notes at even angles.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x58];
    struct DanceState *state;       /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct MusicNoteGroup {
    char pad_00[0x30];
} MusicNoteGroup;

typedef struct DanceState {
    char pad_000[0x4];
    MusicNoteGroup notes[6];        /* 0x004 */
    char pad_124[0x78];
    VEC3 center;                    /* 0x19C */
    char pad_1A8[0x18];
    unsigned char woosh;            /* 0x1C0 */
} DanceState;

struct AnimeWooshConfig;
struct MusicNoteConfig;

extern Moby *D_L07_0025BFC0;
extern PLAYER *g_pActivePlayer;
extern int D_L07_0025BFC8[6];
extern const struct MusicNoteConfig D_L07_0025BFE8;
extern struct AnimeWooshConfig D_L07_0039CEE8;

extern Moby *Countess_GetInstance__Fv(void);
extern Moby *DanceRose_GetMoby__F13DanceRoseType(int type);
extern void AnimeWoosh_AddDrawMoby__FP4Moby(Moby *moby);
extern void AnimeWoosh_Start__FPC16AnimeWooshConfig19AnimeWooshMoveStyle(const struct AnimeWooshConfig *config, int style);
extern void MusicNote_CreateGroup__FP14MusicNoteGroupPC15MusicNoteConfigiUiP4VEC3(MusicNoteGroup *group,
    const struct MusicNoteConfig *config, int system, unsigned int unk_3, VEC3 *center);
extern void MusicNote_Emit__FP14MusicNoteGroupif(MusicNoteGroup *group, int count, float angle);

void Lvl03DanceController_BeginAnimeWoosh__Fv(void)
{
    DanceState *state = D_L07_0025BFC0->state;

    if (state->woosh == 0) {
        unsigned int i;
        float angle;

        AnimeWoosh_AddDrawMoby__FP4Moby(g_pActivePlayer->moby);
        AnimeWoosh_AddDrawMoby__FP4Moby(Countess_GetInstance__Fv());
        if (DanceRose_GetMoby__F13DanceRoseType(1) != 0 && !(DanceRose_GetMoby__F13DanceRoseType(1)->flags & 0x20)) {
            AnimeWoosh_AddDrawMoby__FP4Moby(DanceRose_GetMoby__F13DanceRoseType(1));
        }
        if (DanceRose_GetMoby__F13DanceRoseType(0) != 0 && !(DanceRose_GetMoby__F13DanceRoseType(0)->flags & 0x20)) {
            AnimeWoosh_AddDrawMoby__FP4Moby(DanceRose_GetMoby__F13DanceRoseType(0));
        }
        AnimeWoosh_Start__FPC16AnimeWooshConfig19AnimeWooshMoveStyle(&D_L07_0039CEE8, 1);
        angle = -3.14159274f;
        for (i = 0; i < 6; i++) {
            MusicNote_CreateGroup__FP14MusicNoteGroupPC15MusicNoteConfigiUiP4VEC3(&state->notes[i], &D_L07_0025BFE8,
                D_L07_0025BFC8[i], 0, &state->center);
            MusicNote_Emit__FP14MusicNoteGroupif(&state->notes[i], 10, angle);
            angle += 0.52359879f;
        }
        state->woosh = 1;
    }
}
