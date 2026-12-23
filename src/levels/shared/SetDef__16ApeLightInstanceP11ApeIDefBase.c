/* SetDef__16ApeLightInstanceP11ApeIDefBase -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a light its definition and takes over the kind of light from it; a light
 * of kind 2 is added once to the global list.
 */

struct ApeIDefBase;
struct ApeArray;

typedef struct ApeLightDef {
    char pad_00[0x70];
    int kind;                               /* 0x70 */
} ApeLightDef;

typedef struct ApeLightInstance {
    char pad_00[0xCC];
    ApeLightDef *def;                       /* 0xCC */
    char pad_D0[0x80];
    unsigned char kind;                     /* 0x150 */
    unsigned char listed : 1;
    unsigned char unk_151 : 7;
    unsigned short unk_152;
    unsigned int unk_154;
} __attribute__((aligned(8))) ApeLightInstance;

extern struct ApeArray D_FE_00251730;
extern void SetDef__6ApeObjP11ApeIDefBase(void *self, struct ApeIDefBase *def);
extern int Append__t9ApeTArray1ZP16ApeLightInstanceRCP16ApeLightInstance(struct ApeArray *self,
                                                                         ApeLightInstance **value);

static __inline__ void SetKind(ApeLightInstance *self, int kind)
{
    self->kind = kind;
}

static __inline__ int IsKind(const ApeLightInstance *self, int kind)
{
    return self->kind == kind;
}

void SetDef__16ApeLightInstanceP11ApeIDefBase(ApeLightInstance *self, struct ApeIDefBase *def)
{
    SetDef__6ApeObjP11ApeIDefBase(self, def);
    if (def != 0) {
        SetKind(self, self->def->kind);
    } else {
        SetKind(self, 3);
    }
    if (self->listed == 0 && IsKind(self, 2)) {
        ApeLightInstance *light = self;

        Append__t9ApeTArray1ZP16ApeLightInstanceRCP16ApeLightInstance(&D_FE_00251730, &light);
        self->listed = 1;
    }
}
