/* func_FE_03DE98 -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the front end down: memory card and draw managers, video, sound, system and the
 * Ape world, then clears a flag in the shared globals.
 */

typedef struct MemCardManager MemCardManager;
typedef struct DrawObjManager DrawObjManager;
typedef struct ApeWorld ApeWorld;

typedef struct McpGlobals {
    char pad_00[0x30];
    int flags;                      /* 0x30 */
} McpGlobals;

extern MemCardManager *_14MemCardManager$s_singletonInstance;
extern DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern ApeWorld *D_FE_00105330;
extern McpGlobals *g_pMcpGlobals;

extern void MemCardMgrShutdown__14MemCardManager(MemCardManager *self);
extern void _$_14MemCardManager(MemCardManager *self, int inCharge);
extern void OnLevelStartUpUnLoad__14DrawObjManager(DrawObjManager *self);
extern void _$_14DrawObjManager(DrawObjManager *self, int inCharge);
extern void VID_Terminate__Fv(void);
extern void SNDSTREAM_Shutdown__Fv(void);
extern void SOUND_Shutdown__Fv(void);
extern void SYSTEM_Shutdown__Fv(void);
extern void Unload__8ApeWorld(ApeWorld *self);
extern void Shutdown__3Ape(void);

static __inline__ void DeleteMemCardManager(MemCardManager *manager)
{
    if (manager != 0)
        _$_14MemCardManager(manager, 3);
}

static __inline__ void DeleteDrawObjManager(DrawObjManager *manager)
{
    if (manager != 0)
        _$_14DrawObjManager(manager, 3);
}

void func_FE_03DE98(void)
{
    if (_14MemCardManager$s_singletonInstance != 0) {
        MemCardMgrShutdown__14MemCardManager(_14MemCardManager$s_singletonInstance);
        DeleteMemCardManager(_14MemCardManager$s_singletonInstance);
    }
    if (_14DrawObjManager$s_singletonInstance != 0) {
        OnLevelStartUpUnLoad__14DrawObjManager(_14DrawObjManager$s_singletonInstance);
        DeleteDrawObjManager(_14DrawObjManager$s_singletonInstance);
    }
    VID_Terminate__Fv();
    SNDSTREAM_Shutdown__Fv();
    SOUND_Shutdown__Fv();
    SYSTEM_Shutdown__Fv();
    if (D_FE_00105330 != 0) {
        Unload__8ApeWorld(D_FE_00105330);
        D_FE_00105330 = 0;
    }
    Shutdown__3Ape();
    g_pMcpGlobals->flags &= ~0x100;
}
