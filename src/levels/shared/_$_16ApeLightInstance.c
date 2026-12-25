/* _$_16ApeLightInstance -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a light instance: takes it out of the list of registered lights and
 * of every light set, marks the lights of its kind as changed at the current
 * frame, then destroys the base instance.
 */

typedef struct VMethod VMethod;

/* Set while the light is in the list of registered lights. */
#define LIGHT_LISTED 0x100

typedef struct ApeLightDef {
    char pad_00[0x70];
    int type;                       /* 0x70 */
} ApeLightDef;

typedef struct ApeLightInstance {
    char pad_000[0xC];
    const VMethod *vtbl;            /* 0x00C */
    char pad_010[0xBC];
    ApeLightDef *def;               /* 0x0CC */
    char pad_0D0[0x80];
    unsigned long long flags;       /* 0x150: the kind in the low byte, then LIGHT_LISTED */
} ApeLightInstance;

typedef struct LightArray {
    ApeLightInstance **items;       /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
} LightArray;

typedef struct Ape {
    unsigned int frame;             /* 0x00 */
} Ape;

typedef struct AglGlobals {
    char pad_00[0x44];
    unsigned int globalLightFrame;  /* 0x44 */
    unsigned int localLightFrame;   /* 0x48 */
} AglGlobals;

extern const VMethod _vt$16ApeLightInstance[];
extern LightArray D_FE_00251730;
extern AglGlobals gaglGlobals;
extern Ape *Inst__3Ape(void);
extern void Delete__t9ApeTArray1ZP16ApeLightInstancei(LightArray *self, int index);
extern void Unregister__14ApeLightSetMgrP16ApeLightInstance(ApeLightInstance *light);
extern void _$_11ApeInstance(void *self, int flags);

static __inline__ unsigned int Count(const LightArray *self)
{
    return self->count;
}

static __inline__ ApeLightInstance **At(LightArray *self, unsigned int index)
{
    return &self->items[index];
}

static __inline__ void RemoveLight(ApeLightInstance *light)
{
    unsigned int i;

    for (i = 0; i < Count(&D_FE_00251730); i++) {
        if (*At(&D_FE_00251730, i) == light) {
            Delete__t9ApeTArray1ZP16ApeLightInstancei(&D_FE_00251730, i);
            break;
        }
    }
}

static __inline__ void MarkGlobalLights(AglGlobals *globals, unsigned int frame)
{
    globals->globalLightFrame = frame;
}

static __inline__ void MarkLocalLights(AglGlobals *globals, unsigned int frame)
{
    globals->localLightFrame = frame;
}

void _$_16ApeLightInstance(ApeLightInstance *self, int flags)
{
    self->vtbl = _vt$16ApeLightInstance;
    if (self->flags & LIGHT_LISTED)
        RemoveLight(self);
    Unregister__14ApeLightSetMgrP16ApeLightInstance(self);
    switch (self->def->type) {
    case 0:
    case 1:
        MarkGlobalLights(&gaglGlobals, Inst__3Ape()->frame);
        break;
    default:
        MarkLocalLights(&gaglGlobals, Inst__3Ape()->frame);
        break;
    }
    _$_11ApeInstance(self, flags);
}
