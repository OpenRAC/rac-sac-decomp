/* Snowmobile_Ignore__FP4Mobyb -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the collision tests of the snowmobile ignore other vehicles, or not.
 *
 * Adapted from rac-sac-decomp src/levels/26_damrace/EnemyEliteCar_Ignore__FP4Mobyb.c.
 */

typedef struct VehicleHit {
    char pad_00[0xC];
    unsigned short flags;   /* 0x0C */
    char pad_0E[0xA];
} VehicleHit;

typedef struct VehicleEnemy {
    char pad_00[0x60];
    VehicleHit hits[2];     /* 0x60 */
} VehicleEnemy;

typedef struct Moby {
    char pad_00[0x58];
    VehicleEnemy *vars;     /* 0x58 */
} Moby;

static __inline__ void MarkHit(VehicleHit *h, int bit) { h->flags |= bit; }
static __inline__ void ClearHit(VehicleHit *h, int bit) { h->flags &= ~bit; }

void Snowmobile_Ignore__FP4Mobyb(Moby *moby, int ignore)
{
    VehicleEnemy *v = moby->vars;

    if (ignore) {
        MarkHit(&v->hits[0], 8);
        MarkHit(&v->hits[1], 8);
    } else {
        ClearHit(&v->hits[0], 8);
        ClearHit(&v->hits[1], 8);
    }
}
