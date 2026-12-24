/* func_0015BC18 -- 136 bytes.
 *
 * A function of the boot executable at 0x0015BC18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the plugin path into a system and passes it to the plugin factory
 * when there is one. Returns 0, 32 once the system is initialised, or 37
 * when the path does not fit in 256 bytes.
 */

typedef struct System {
    char pad_000[0x10];
    int initialised;
    char pad_014[0x6F8];
    void *factory;
    char path[0x100];
} System;

extern int func_001532B0(const char *text);
extern char *func_00153328(char *target, const char *source, int size);
extern int func_0016D550(void *factory, const char *path);

int func_0015BC18(System *self, const char *path)
{
    if (self->initialised) return 32;
    if (func_001532B0(path) >= 256) return 37;
    func_00153328(self->path, path, 256);
    if (self->factory) func_0016D550(self->factory, self->path);
    return 0;
}
