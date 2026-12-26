/* Register__14ApeLightSetMgrP16ApeLightInstance -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a light to every light set whose number appears in the name of the light, as numbers separated by
 * underscores. Only the first two light types are handled.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct ApeLightDef {
    char pad_00[0x70];
    int type;                       /* 0x70 */
} ApeLightDef;

typedef struct ApeLightInstance {
    char pad_00[0xC];
    const VMethod *vtable;          /* 0x0C */
    char pad_10[0xBC];
    ApeLightDef *def;               /* 0xCC */
} ApeLightInstance;

struct ApeLightSet;
extern unsigned char D_FE_0010A6B8;
extern char *Strchr__9ApeStringPCci(const char *text, int c);
extern int StrToInt__9ApeStringPCcUi(const char *text, unsigned int base);
extern struct ApeLightSet *GetFromID__14ApeLightSetMgrUc(unsigned char id);
extern void Add__11ApeLightSetP16ApeLightInstance(struct ApeLightSet *set, ApeLightInstance *light);

static __inline__ const char *GetName(ApeLightInstance *light)
{
    const VMethod *method = &light->vtable[3];

    return ((const char *(*)(void *))method->func)((char *)light + method->delta);
}

static __inline__ int ParseId(const char *text)
{
    return StrToInt__9ApeStringPCcUi(text, 10);
}

void Register__14ApeLightSetMgrP16ApeLightInstance(ApeLightInstance *light)
{
    if (D_FE_0010A6B8) {
        switch (light->def->type) {
        case 0:
        case 1: {
            const char *text = Strchr__9ApeStringPCci(GetName(light), '_');

            if (text != 0) {
                const char *start = text + 1;

                while ((text = Strchr__9ApeStringPCci(start, '_')) != 0) {
                    struct ApeLightSet *set;

                    set = GetFromID__14ApeLightSetMgrUc(ParseId(text + 1));
                    start = text + 1;
                    if (set != 0) {
                        Add__11ApeLightSetP16ApeLightInstance(set, light);
                    }
                }
            }
            break;
        }
        }
    }
}
