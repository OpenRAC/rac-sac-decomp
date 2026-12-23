/* Teleport_Spawn__FP4MobyPC14TeleportConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a teleport effect actor and, when a slot was free, constructs it and
 * starts it on the given moby.
 */

typedef struct Moby Moby;
typedef struct TeleportConfig TeleportConfig;
typedef struct ACTOR_Troupe ACTOR_Troupe;

typedef struct Teleport {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    void *vtable;               /* 0x08 */
    char pad_0C[0x10];
    int active;                 /* 0x1C */
} Teleport;

extern ACTOR_Troupe D_L01_003B3208;
extern char _vt$8Teleport[];

extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, ACTOR_Troupe *troupe, int count);
extern void Spawn__8TeleportP4MobyPC14TeleportConfig(Teleport *self, Moby *moby, const TeleportConfig *config);

static __inline__ Teleport *ConstructTeleport(void *mem)
{
    Teleport *self = (Teleport *)mem;

    if (self != 0) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtable = _vt$8Teleport;
        self->active = 0;
    }
    return self;
}

void Teleport_Spawn__FP4MobyPC14TeleportConfig(Moby *moby, const TeleportConfig *config)
{
    int ok = 0;
    void *mem = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L01_003B3208, 1);

    if (ok != 0) {
        Spawn__8TeleportP4MobyPC14TeleportConfig(ConstructTeleport(mem), moby, config);
    }
}
