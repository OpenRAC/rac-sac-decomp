/* DestroyShadowCaster__23AglStencilShadowMgrBaseP15AglShadowCaster -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a shadow caster from the list and deletes it. The shared disc shadow
 * stays.
 */

typedef struct AglTopology {
    char pad_000[0x110];
    unsigned long long flags;   /* 0x110 */
    char pad_118[0x18];
    void *skeleton;             /* 0x130 */
} AglTopology;

typedef struct AglShadowCaster {
    AglTopology *topology;      /* 0x00 */
    void *list;                 /* 0x04 */
    unsigned char isDisc;       /* 0x08 */
    float radius;               /* 0x0C */
} AglShadowCaster;

typedef struct ShadowCasterArray {
    AglShadowCaster **items;    /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short itemSize;             /* 0x0C */
    int flags;                  /* 0x10 */
} ShadowCasterArray;

extern ShadowCasterArray _23AglStencilShadowMgrBase$s_shadowCasters;

static __inline__ unsigned int Count(const ShadowCasterArray *self) { return self->count; }

extern void Delete__t9ApeTArray1ZP15AglShadowCasteri(ShadowCasterArray *self, int index);
extern void _$_15AglShadowCaster(AglShadowCaster *self, int in_charge);

static __inline__ AglShadowCaster **At(const ShadowCasterArray *self, unsigned int i) { return &self->items[i]; }

static __inline__ void DeleteCaster(AglShadowCaster *caster)
{
    if (caster != 0)
        _$_15AglShadowCaster(caster, 3);
}

void DestroyShadowCaster__23AglStencilShadowMgrBaseP15AglShadowCaster(AglShadowCaster *caster)
{
    unsigned char i;

    if (!caster->isDisc) {
        for (i = 0; i < Count(&_23AglStencilShadowMgrBase$s_shadowCasters); i++) {
            if (*At(&_23AglStencilShadowMgrBase$s_shadowCasters, i) == caster) {
                Delete__t9ApeTArray1ZP15AglShadowCasteri(&_23AglStencilShadowMgrBase$s_shadowCasters, i);
                DeleteCaster(caster);
                break;
            }
        }
    }
}
