/* OnFinishDelFile__14MemCardManageriPv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Completion callback for a memory card file delete. A non-negative result
 * returns 1; a -4 result with a clear flag in the request also returns 1; any other
 * failure reports a task error through the memory card manager and returns 0.
 */

struct MemCardManager {
    unsigned char pad_000[0x314];
    int field_314;   /* 0x314 */
    int field_318;   /* 0x318 */
};

struct FileRequest {
    unsigned char pad_00[8];
    unsigned char field_08;   /* 0x08 */
};

extern struct MemCardManager *_14MemCardManager$s_singletonInstance;
extern void SetTaskError__14MemCardManagerPCciiii(struct MemCardManager *self, const char *msg, int a, int b, int c, int d);

int OnFinishDelFile__14MemCardManageriPv(int result, struct FileRequest *req)
{
    struct MemCardManager *mgr;
    int idx;

    if (result >= 0) {
        return 1;
    }
    if (result == -4 && req->field_08 == 0) {
        return 1;
    }
    mgr = _14MemCardManager$s_singletonInstance;
    idx = mgr->field_318;
    SetTaskError__14MemCardManagerPCciiii(mgr, 0, *(int *)*(int **)((char *)mgr + idx * 0x44 + 0xF4), result, idx, mgr->field_314);
    return 0;
}
