/* ContagiousCharge_Spawn__FP4MobyPC22ContagiousChargeConfigUiT0 -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a contagious charge from its actor list, constructs it and starts it on the
 * given object; nothing happens when the list is full.
 */

struct Moby;
struct ContagiousChargeConfig;

typedef struct ContagiousCharge {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[0xC];
    int field_18;                   /* 0x18 */
} ContagiousCharge;

extern char D_L01_003B2B90[];
extern char _vt$16ContagiousCharge[];

extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, void *troupe, int wanted);
extern void Spawn__16ContagiousChargeP4MobyPC22ContagiousChargeConfigUiT1(ContagiousCharge *self, struct Moby *moby, const struct ContagiousChargeConfig *config, unsigned int flags, struct Moby *source);

/* Constructs a charge in the given memory, if there is any. */
static __inline__ ContagiousCharge *Construct(ContagiousCharge *self)
{
    if (self != 0) {
        self->field_00 = 0;
        self->field_04 = 0;
        self->vtable = _vt$16ContagiousCharge;
        self->field_18 = 0;
    }
    return self;
}

void ContagiousCharge_Spawn__FP4MobyPC22ContagiousChargeConfigUiT0(struct Moby *moby, const struct ContagiousChargeConfig *config, unsigned int flags, struct Moby *source)
{
    int count = 0;
    void *memory = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, D_L01_003B2B90, 1);

    if (count != 0)
        Spawn__16ContagiousChargeP4MobyPC22ContagiousChargeConfigUiT1(Construct(memory), moby, config, flags, source);
}
