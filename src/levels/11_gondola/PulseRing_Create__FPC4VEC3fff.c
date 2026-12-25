/* PulseRing_Create__FPC4VEC3fff -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one pulse ring at a position; its life starts at 1 and runs down by
 * a step of one over the given time.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PulseRing {
    VEC3 pos;                               /* 0x00 */
    float range;                            /* 0x0C */
    float width;                            /* 0x10 */
    float life;                             /* 0x14 */
    float step;                             /* 0x18 */
} PulseRing;

typedef struct ACTOR_Troupe ACTOR_Troupe;

extern ACTOR_Troupe D_L11_003CD998;
extern PulseRing *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, ACTOR_Troupe *troupe, int wanted);

void PulseRing_Create__FPC4VEC3fff(const VEC3 *pos, float width, float range, float time)
{
    int count;
    PulseRing *ring = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, &D_L11_003CD998, 1);

    if (count != 0) {
        ring->pos.x = pos->x;
        ring->pos.y = pos->y;
        ring->pos.z = pos->z;
        ring->life = 1.0f;
        ring->step = 1.0f / time;
        ring->width = width;
        ring->range = range;
    }
}
