/* GCS_Ship_Init__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the state of the player's ship, creates the laser object at the ship's place and
 * attaches it to the ship. The list of the state is emptied twice, by its constructor and again
 * by the ship itself.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct GCS_ShipList {
    void *first;                            /* 0x00 */
} GCS_ShipList;

typedef struct GCS_ShipState {
    char pad_00[0x4C];
    GCS_ShipList list;                      /* 0x4C */
} GCS_ShipState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    GCS_ShipState *state;                   /* 0x58 */
} Moby;

typedef struct GCSHIP {
    Moby *moby;                             /* 0x000 */
    char pad_004[0x11C];
    int field_120;                          /* 0x120 */
    char pad_124[0xD0];
    Moby *laser;                            /* 0x1F4 */
} GCSHIP;

extern GCSHIP g_gcship;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void GCLASER_Attach__FP4MobyT0(Moby *laser, Moby *ship);

/* Constructs the state in place, when there is room for it. */
static __inline__ GCS_ShipState *ConstructState(GCS_ShipState *state)
{
    if (state != 0) {
        state->list.first = 0;
    }
    return state;
}

int GCS_Ship_Init__FP4Moby(Moby *self)
{
    GCS_ShipState *state = ConstructState(self->state);

    state->list.first = 0;
    g_gcship.laser = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x4D367D2A, 0x4D367D2A, &g_gcship.moby->matrix, 0);
    if (g_gcship.laser == 0) {
        return 0;
    }
    GCLASER_Attach__FP4MobyT0(g_gcship.laser, g_gcship.moby);
    g_gcship.field_120 = 0;
    return 1;
}
