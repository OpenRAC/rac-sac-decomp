/* Serialize__11ApeInstanceRQ33IFF3Obj6Header -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the instance part of an object header: a signed byte, the fog group, the
 * locked PVS region and light set, and the light group, which falls back to the
 * definition's. As in the retail, the same header field is tested twice and sets
 * both the PVS region and the light set.
 */

typedef struct Header {
    unsigned char pad_00[0x30];
    unsigned int flags;                     /* 0x30 */
    unsigned char pad_34[0x34];
    unsigned int pvsRegion;                 /* 0x68 */
    unsigned int lightGroup;                /* 0x6C */
    unsigned char unk_70;                   /* 0x70 */
    unsigned char unk_71;                   /* 0x71 */
    unsigned char fogGroup;                 /* 0x72 */
} Header;

typedef struct ApeIDefBase {
    unsigned char pad_00[0x68];
    unsigned int lightGroup;                /* 0x68 */
} ApeIDefBase;

typedef struct ApeInstance {
    unsigned char pad_00[0xA0];
    unsigned long long flags_0A0;           /* 0xA0 */
    unsigned char pad_A8[0x24];
    ApeIDefBase *def;                       /* 0xCC */
    unsigned char pad_D0[0x40];
    void *light;                            /* 0x110 */
    unsigned int lightGroup;                /* 0x114 */
    unsigned char pad_118[0x18];
    union {
        unsigned long long flags;           /* 0x130 */
        struct {
            unsigned char colour[4];        /* 0x130 */
            signed char unk_134;            /* 0x134 */
        } bytes;
    } state;
    unsigned int lockedPvsRegion;           /* 0x138 */
    unsigned int lockedLightSet;            /* 0x13C */
} ApeInstance;

extern int Serialize__6ApeObjRQ33IFF3Obj6Header(ApeInstance *self, Header *header);
extern void SetLightGroup__11ApeInstanceUi(ApeInstance *self, unsigned int group);
extern void *Create__11AglLightMgr(void);

static __inline__ void SetField134(ApeInstance *self, int value)
{
    self->state.bytes.unk_134 = value;
}

static __inline__ void SetFogGroup(ApeInstance *self, unsigned int group)
{
    self->state.flags = (self->state.flags & ~(1ULL << 48))
                      | ((unsigned long long)(group & 1) << 48);
}

static __inline__ void ApplyPvsRegion(ApeInstance *self, unsigned int region)
{
    if (region != 0) {
        self->lockedPvsRegion = region;
        self->flags_0A0 |= 1ULL << 49;
    }
}

static __inline__ void ApplyLightSet(ApeInstance *self, unsigned int lightSet)
{
    if (lightSet != 0) {
        self->lockedLightSet = lightSet;
        self->flags_0A0 |= 1ULL << 50;
    }
}

void Serialize__11ApeInstanceRQ33IFF3Obj6Header(ApeInstance *self, Header *header)
{
    Serialize__6ApeObjRQ33IFF3Obj6Header(self, header);
    SetField134(self, header->unk_71);
    SetFogGroup(self, header->fogGroup);
    ApplyPvsRegion(self, header->pvsRegion);
    ApplyLightSet(self, header->pvsRegion);
    if (header->flags & 0x100) {
        SetLightGroup__11ApeInstanceUi(self, header->lightGroup);
    } else if (self->def != 0) {
        SetLightGroup__11ApeInstanceUi(self, self->def->lightGroup);
    }
    if (self->lightGroup != 0) {
        self->light = Create__11AglLightMgr();
    }
}
