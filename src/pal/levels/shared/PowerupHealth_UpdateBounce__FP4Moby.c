/* PowerupHealth_UpdateBounce__FP4Moby -- 268 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steps a bouncing powerup: scales its velocity into the position, applies gravity, and lands it at the fall height when it reaches the floor.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_19CC90.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x34];
    Vec3 vel;              /* 0x34 */
    float f10;             /* 0x40 */
    char pad44[0xC];
    float f20;             /* 0x50 */
} Rec;

typedef struct {
    char pad00[0x30];
    Vec3 pos;              /* 0x30 */
    char pad3C[9];
    unsigned char state_45; /* 0x45 */
    char pad46[0xE];
    Rec *rec_54;           /* 0x54 */
} Obj;

extern int PowerupShared_IncCheckFallTimeout__FP4Moby(Obj *o);
extern void PowerupHealth_UpdateSphereEffect__FP4Moby(Obj *o);

static __inline__ void Scale(Vec3 *out, Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void Add(Vec3 *a, Vec3 *b)
{
    a->x = a->x + b->x;
    a->y = a->y + b->y;
    a->z = a->z + b->z;
}

void PowerupHealth_UpdateBounce__FP4Moby(Obj *o)
{
    Vec3 v;
    Vec3 d;
    Rec *r;

    r = o->rec_54;
    Scale(&v, &r->vel, 1.0f / 25.0f);
    r->f10 = r->f10 - v.y;
    Add(&o->pos, &v);
    r->vel.y = r->vel.y + -(9.8f * (1.0f / 25.0f));
    if (PowerupShared_IncCheckFallTimeout__FP4Moby(o) == 0) {
        if (r->f10 >= r->f20) {
            d.x = 0;
            d.z = 0;
            d.y = r->f10 - r->f20;
            o->pos.y = o->pos.y + d.y;
            o->state_45 = 2;
        }
        PowerupHealth_UpdateSphereEffect__FP4Moby(o);
    }
}
