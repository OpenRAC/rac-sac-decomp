/* StaticTrail_Spawn__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a trail from the pool, if one is free, and attaches it to the moby.
 */

typedef struct Moby Moby;
typedef struct ACTOR_Troupe ACTOR_Troupe;

typedef struct StaticTrail {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtable;             /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
} StaticTrail;

extern const int _vt$11StaticTrail[];
extern ACTOR_Troupe D_L19_003C3788;
extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, ACTOR_Troupe *troupe, int count);
extern void Spawn__11StaticTrailP4Moby(StaticTrail *self, Moby *moby);

static __inline__ StaticTrail *Construct(StaticTrail *trail)
{
    if (trail != 0) {
        trail->unk_00 = 0;
        trail->unk_04 = 0;
        trail->vtable = _vt$11StaticTrail;
        trail->unk_0C = 0;
    }
    return trail;
}

void StaticTrail_Spawn__FP4Moby(Moby *self)
{
    int emitted = 0;
    void *memory = ACTOR_Emit__FPiP12ACTOR_Troupei(&emitted, &D_L19_003C3788, 1);

    if (emitted != 0)
        Spawn__11StaticTrailP4Moby(Construct(memory), self);
}
