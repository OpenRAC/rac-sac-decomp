/* func_L01_0250E8 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the level down: drawing, memory card, video, sound, system and world.
 */

typedef struct DrawObjManager DrawObjManager;
typedef struct MemCardManager MemCardManager;
typedef struct ApeWorld ApeWorld;

typedef struct DrawObjManagerRef { DrawObjManager *instance; } DrawObjManagerRef;
typedef struct MemCardManagerRef { MemCardManager *instance; } MemCardManagerRef;

typedef struct McpGlobals {
    char pad_00[0x30];
    int flags;                  /* 0x30 */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern ApeWorld *D_L01_0024D580;
extern McpGlobalsRef g_pMcpGlobals;

extern void _$_14DrawObjManager(DrawObjManager *self, int flags);
extern void MemCardMgrShutdown__14MemCardManager(MemCardManager *self);
extern void _$_14MemCardManager(MemCardManager *self, int flags);
extern void VID_Terminate__Fv(void);
extern void SNDSTREAM_Shutdown__Fv(void);
extern void SOUND_Shutdown__Fv(void);
extern void SYSTEM_Shutdown__Fv(void);
extern void LEVEL_UnInit__Fv(void);
extern void Unload__8ApeWorld(ApeWorld *self);
extern void Shutdown__3Ape(void);

void func_L01_0250E8(void)
{
    if (_14DrawObjManager$s_singletonInstance.instance != 0)
        _$_14DrawObjManager(_14DrawObjManager$s_singletonInstance.instance, 3);
    if (_14MemCardManager$s_singletonInstance.instance != 0) {
        MemCardMgrShutdown__14MemCardManager(_14MemCardManager$s_singletonInstance.instance);
        if (_14MemCardManager$s_singletonInstance.instance != 0)
            _$_14MemCardManager(_14MemCardManager$s_singletonInstance.instance, 3);
    }
    VID_Terminate__Fv();
    SNDSTREAM_Shutdown__Fv();
    SOUND_Shutdown__Fv();
    SYSTEM_Shutdown__Fv();
    LEVEL_UnInit__Fv();
    if (D_L01_0024D580 != 0) {
        Unload__8ApeWorld(D_L01_0024D580);
        D_L01_0024D580 = 0;
    }
    Shutdown__3Ape();
    g_pMcpGlobals.instance->flags &= ~0x100;
}
