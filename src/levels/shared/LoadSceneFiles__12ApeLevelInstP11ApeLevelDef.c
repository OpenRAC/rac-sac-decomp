/* LoadSceneFiles__12ApeLevelInstP11ApeLevelDef -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads every scene file of the level definition into the world of the level
 * instance, with a profiler section around each file while profiling is on.
 */

typedef struct SceneFileArray {
    const char **items;                     /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
    char pad_08[0xC];
} SceneFileArray;

typedef struct ApeLevelDef {
    char pad_00[0xA8];
    SceneFileArray sceneFiles;              /* 0xA8 */
} ApeLevelDef;

typedef struct ApeLevelInst {
    void *world;                            /* 0x00 */
} ApeLevelInst;

extern unsigned char _11ApeProfiler$s_profiling;
extern const char D_FE_001122C0[];
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Begin__11ApeProfilerPCc(const char *name);
extern int Load__8ApeWorldPCcb(void *world, const char *path, int async);
extern void End__11ApeProfiler(void);

static __inline__ unsigned int Count(const SceneFileArray *self)
{
    return self->count;
}

static __inline__ const char **At(const SceneFileArray *self, unsigned int index)
{
    return &self->items[index];
}

void LoadSceneFiles__12ApeLevelInstP11ApeLevelDef(ApeLevelInst *self, ApeLevelDef *def)
{
    unsigned int i;

    for (i = 0; i < Count(&def->sceneFiles); i++) {
        const char *path = *At(&def->sceneFiles, i);

        if (_11ApeProfiler$s_profiling) {
            Begin__11ApeProfilerPCc(Make__9ApeStringPCce(D_FE_001122C0, path));
        }
        Load__8ApeWorldPCcb(self->world, path, 0);
        if (_11ApeProfiler$s_profiling) {
            End__11ApeProfiler();
        }
    }
}
