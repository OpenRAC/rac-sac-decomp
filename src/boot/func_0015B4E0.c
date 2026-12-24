/* func_0015B4E0 -- 240 bytes.
 *
 * A function of the boot executable at 0x0015B4E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates the plugin factory of a system in memory from the pool of the
 * module state, connects it to the system, gives it the plugin path and
 * registers the three built-in codecs with their priorities. Then sets the
 * word at 0x14 of the system to 1. Returns 0, 43 when there is no memory, or
 * the error of the connection.
 */

typedef struct ModuleState {
    void *unk_00;
    void *pool;
} ModuleState;
typedef struct Factory Factory;
typedef struct System {
    char pad_000[0x14];
    int unk_014;
    char pad_018[0x6F4];
    Factory *factory;
    char path[0x100];
    int unk_810;
} System;

extern ModuleState *D_001B7E50;
extern const char D_002015C0[];

extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void *func_00164028(void);
extern void *func_00167038(void);
extern void *func_00167338(void);
extern int func_0016C500(Factory *self);
extern int func_0016C858(Factory *self, void *description, int *handle, unsigned int priority);
extern Factory *func_0016D478(void *block);
extern int func_0016D530(Factory *self, System *system);
extern int func_0016D550(Factory *self, const char *path);

int func_0015B4E0(System *self)
{
    int result;
    Factory *factory = func_00138058(D_001B7E50->pool, 684, D_002015C0, 3697, 0, 0);

    if (factory) factory = func_0016D478(factory);
    self->factory = factory;
    if (!self->factory) return 43;
    result = func_0016D530(self->factory, self);
    if (result) return result;
    func_0016D550(self->factory, self->path);
    func_0016C500(self->factory);
    func_0016C858(self->factory, func_00164028(), &self->unk_810, 300);
    func_0016C858(self->factory, func_00167338(), 0, 500);
    func_0016C858(self->factory, func_00167038(), 0, 2600);
    self->unk_014 = 1;
    return 0;
}
