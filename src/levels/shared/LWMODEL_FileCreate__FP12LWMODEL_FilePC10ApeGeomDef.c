/* LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the model's instance of a geometry definition, registers it with the
 * world and hides it. Without a definition there is no instance.
 */

struct ApeGeomDef;
struct ApeGeomInstance;
struct ApeWorld;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    struct ApeGeomInstance *instance;       /* 0x10 */
} LWMODEL_File;

typedef struct WorldSlot {
    struct ApeWorld *world;                 /* 0x00 */
} WorldSlot;

typedef struct McpGlobals {
    char pad_00[0x1C09C];
    WorldSlot *slot;                        /* 0x1C09C */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *instance;
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern struct ApeGeomInstance *Create__18ApeGeomInstanceMgrP10ApeGeomDef(const struct ApeGeomDef *def);
extern void RegisterResource__8ApeWorldP10ApeBaseObj(struct ApeWorld *self, void *object);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const struct ApeGeomDef *def)
{
    if (def != 0) {
        file->instance = Create__18ApeGeomInstanceMgrP10ApeGeomDef(def);
        RegisterResource__8ApeWorldP10ApeBaseObj(g_pMcpGlobals.instance->slot->world, file->instance);
        SetVisible__6ApeObjbT1(file->instance, 0, 0);
    } else {
        file->instance = 0;
    }
}
