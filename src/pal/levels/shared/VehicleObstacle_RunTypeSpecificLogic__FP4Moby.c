/* VehicleObstacle_RunTypeSpecificLogic__FP4Moby -- 292 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the extra behaviour of the obstacle's type while its group is current:
 * the floating kinds bob together, the gap hurts the vehicle.
 */

typedef struct {
    unsigned char updated; /* 0x00 */
    float offset;          /* 0x04 */
    float previous;        /* 0x08 */
    float phase;           /* 0x0C */
} BobData;

typedef struct {
    unsigned int type; /* 0x00 */
} ObstacleInfo;

typedef struct {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
    ObstacleInfo *info; /* 0x0C */
} ObstacleState;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;   /* 0x45 */
    char pad_46[0x12];
    ObstacleState *state; /* 0x58 */
    char pad_5C[0x1F];
    unsigned char group;  /* 0x7B */
} Moby;

extern BobData D_L08_001F06D8;

extern float sinf(float x);
extern int VehicleSection_GetCurrentGroupID__Fv(void);
extern void VehicleObstacle_GapDamage__FP4Moby(Moby *self);

void VehicleObstacle_RunTypeSpecificLogic__FP4Moby(Moby *self)
{
    ObstacleState *state = self->state;

    if (self->mode != 1 && self->group == VehicleSection_GetCurrentGroupID__Fv()) {
        unsigned int type = state->info->type;

        if (type == 0x972E4DCD || type == 0xB680F34B) {
            if (!D_L08_001F06D8.updated) {
                D_L08_001F06D8.previous = D_L08_001F06D8.offset;
                D_L08_001F06D8.offset = sinf(D_L08_001F06D8.phase) * 0.1f;
                D_L08_001F06D8.phase += 12.0f * (1.0f / 50.0f);
                if (D_L08_001F06D8.phase >= 6.28318548f) {
                    D_L08_001F06D8.phase -= 6.28318548f;
                }
                D_L08_001F06D8.updated = 1;
            }
            state->y += D_L08_001F06D8.offset - D_L08_001F06D8.previous;
        } else if (type == 0xDE3AAC35) {
            VehicleObstacle_GapDamage__FP4Moby(self);
        }
    }
}
