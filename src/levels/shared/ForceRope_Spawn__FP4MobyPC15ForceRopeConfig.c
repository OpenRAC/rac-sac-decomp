/* ForceRope_Spawn__FP4MobyPC15ForceRopeConfig -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a force rope from its actor troupe, constructs it and starts it on the
 * given moby. Returns the rope, or 0 when none is free.
 */

struct Moby;
struct ForceRopeConfig;
struct ACTOR_Troupe;

typedef struct ForceRope {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    const void *vtable;                     /* 0x08 */
    const struct ForceRopeConfig *config;   /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    struct Moby *moby;                      /* 0x18 */
} ForceRope;

extern struct ACTOR_Troupe D_L01_003B2C68;
extern char _vt$9ForceRope[];

extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, struct ACTOR_Troupe *troupe, int n);
extern int Spawn__9ForceRopeP4MobyPC15ForceRopeConfig(ForceRope *self, struct Moby *moby, const struct ForceRopeConfig *config);

static __inline__ ForceRope *Construct(ForceRope *self)
{
    if (self != 0) {
        self->field_00 = 0;
        self->field_04 = 0;
        self->vtable = _vt$9ForceRope;
        self->field_10 = 0;
        self->field_14 = 0;
    }
    return self;
}

ForceRope *ForceRope_Spawn__FP4MobyPC15ForceRopeConfig(struct Moby *moby, const struct ForceRopeConfig *config)
{
    int count = 0;
    ForceRope *rope;

    rope = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, &D_L01_003B2C68, 1);
    if (count == 0)
        return 0;
    Construct(rope);
    Spawn__9ForceRopeP4MobyPC15ForceRopeConfig(rope, moby, config);
    return rope;
}
