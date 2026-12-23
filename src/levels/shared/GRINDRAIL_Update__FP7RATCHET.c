/* GRINDRAIL_Update__FP7RATCHET -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the rail grinding state for one frame, tilts the player along the distance
 * travelled and, when asked to, draws the current rail as line segments.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct Curve {
    int unk_00;
    VEC4 *points;         /* 0x04 */
    char pad_08[0xC];
    unsigned short count; /* 0x14 */
} Curve;

typedef struct GrindRailParams {
    char pad_00[0x10];
    Curve *mainPath;  /* 0x10 */
    int unk_14;
    Curve *paths[20]; /* 0x18 */
} GrindRailParams;

typedef struct Moby {
    char pad_00[0x54];
    GrindRailParams *params; /* 0x54 */
} Moby;

typedef struct RATCHET {
    char pad_000[0x30];
    VEC3 pos;                /* 0x030 */
    char pad_03C[0x308];
    int weapon;              /* 0x344 */
    char pad_348[0x772];
    unsigned short substate; /* 0xABA */
    char pad_ABC[0x25C];
    Moby *rail;              /* 0xD18 */
    char pad_D1C[0x20];
    int pathIndex;           /* 0xD3C */
} RATCHET;

extern unsigned char g_grindrail_draw_rail;
extern Moby *GRINDRAIL_TestEnterState__FP7RATCHET(RATCHET *self);
extern void GRINDRAIL_UpdateSubstates__FP7RATCHET(RATCHET *self);
extern void GRINDRAIL_ChangeSubstates__FP7RATCHET(RATCHET *self);
extern void func_L03_135C08(RATCHET *self, const VEC3 *movement);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(RATCHET *player, unsigned int weapon);
extern void DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(const VEC3 *start, const VEC3 *end, unsigned int color, int depthTest);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ Curve *GetCurrentPath(const RATCHET *self)
{
    if (self->rail) {
        GrindRailParams *params = self->rail->params;

        if (self->pathIndex >= 0) {
            return params->paths[self->pathIndex];
        }
        return params->mainPath;
    }
    return 0;
}

void GRINDRAIL_Update__FP7RATCHET(RATCHET *self)
{
    if (self->rail || GRINDRAIL_TestEnterState__FP7RATCHET(self)) {
        VEC3 previous;
        VEC3 movement;

        Copy(&previous, &self->pos);
        GRINDRAIL_UpdateSubstates__FP7RATCHET(self);
        GRINDRAIL_ChangeSubstates__FP7RATCHET(self);
        if (self->substate != 9 && self->substate != 5) {
            Subtract(&movement, &self->pos, &previous);
            func_L03_135C08(self, &movement);
            SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
            if (self->weapon != 1) {
                WEAPON_SetNextWeapon__FP6PLAYERUi(self, 1);
            }
        }
        if (g_grindrail_draw_rail) {
            Curve *path = GetCurrentPath(self);

            if (path) {
                VEC4 *point = path->points;
                VEC4 *last = path->points + path->count - 1;

                for (; point != last; point++) {
                    DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib((const VEC3 *)point, (const VEC3 *)(point + 1), 0xFF00FFFF, 1);
                }
            }
        }
    }
}
