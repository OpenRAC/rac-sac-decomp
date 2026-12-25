/* VehicleFormation_ClampToCorrectSideOfClank__FP4MobyP4VEC3i -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a position on the side of the player vehicle that its slot in the formation
 * asks for.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct FormationParams {
    struct Moby *next;              /* 0x00 */
    float duration;                 /* 0x04 */
    char pad_08[5];
    unsigned char formation;        /* 0x0D */
} FormationParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    FormationParams *params;        /* 0x54 */
} Moby;

extern Moby *g_cvPMoby;

void VehicleFormation_ClampToCorrectSideOfClank__FP4MobyP4VEC3i(Moby *self, VEC3 *pos, int side)
{
    if (self->params->formation == 0) {
        if (side == 0) {
            if (pos->x < g_cvPMoby->pos.x)
                pos->x = g_cvPMoby->pos.x;
        } else {
            if (pos->x > g_cvPMoby->pos.x)
                pos->x = g_cvPMoby->pos.x;
        }
    } else {
        if (side == 1) {
            if (pos->x < g_cvPMoby->pos.x)
                pos->x = g_cvPMoby->pos.x;
        } else if (side == 2) {
            if (pos->x > g_cvPMoby->pos.x)
                pos->x = g_cvPMoby->pos.x;
        }
    }
}
