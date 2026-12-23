/* UpdateSync__14MemCardManager -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Polls the memory card sync call and forwards the result to the running or
 * finished callback when a callback is pending.
 */

struct MemCardManager {
    unsigned char pad_00[0xD4];
    int sync_result;      /* 0xD4 */
    int sync_cmd;         /* 0xD8 */
    int sync_nread;       /* 0xDC */
    unsigned char pad_E0[0x314 - 0xE0];
    int pending;          /* 0x314 */
};

extern int sceMcSync(int mode, int *cmd, int *nread);
extern void OnCbFunctionRunning__14MemCardManagerii(struct MemCardManager *self, int cmd, int nread);
extern void OnCbFunctionFinished__14MemCardManagerii(struct MemCardManager *self, int cmd, int nread);

void UpdateSync__14MemCardManager(struct MemCardManager *self)
{
    int r = sceMcSync(1, &self->sync_cmd, &self->sync_nread);

    self->sync_result = r;
    switch (r) {
    case -1:
        break;
    case 0:
        if (self->pending > 0) {
            OnCbFunctionRunning__14MemCardManagerii(self, self->sync_cmd, self->sync_nread);
        }
        break;
    case 1:
        if (self->pending > 0) {
            OnCbFunctionFinished__14MemCardManagerii(self, self->sync_cmd, self->sync_nread);
        }
        break;
    }
}
