/* func_0015AD80 -- 340 bytes.
 *
 * A function of the boot executable at 0x0015AD80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates a file object in memory from the pool of the module state and
 * stores its address: the kind for memory when the second argument is set,
 * else the kind for user functions when D_001B8048 is set, else the default
 * kind. The three kinds share the base set up by func_001690A0 and differ in
 * size, method table and first fields. Returns 0, 37 without a place for the
 * result, or 43 when there is no memory.
 */

typedef struct ModuleState {
    void *unk_00;
    void *pool;
} ModuleState;
typedef struct File {
    char pad_000[0x24];
    int type;
    char pad_028[0x16C];
    const void *methods;
    char pad_198[4];
    int unk_19C;
    int unk_1A0;
    int unk_1A4;
    int unk_1A8;
    int unk_1AC;
    int unk_1B0;
} File;

extern ModuleState *D_001B7E50;
extern int D_001B8048;
extern const char D_002015C0[];
extern const int D_00201EF8[];
extern const int D_00201F80[];
extern const int D_00202090[];

extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern File *func_001690A0(File *self);

static __inline__ File *MemoryFile(File *self)
{
    func_001690A0(self);
    self->methods = D_00201F80;
    self->type = 1;
    return self;
}

static __inline__ File *UserFile(File *self)
{
    func_001690A0(self);
    self->methods = D_00202090;
    self->unk_1AC = 0;
    self->unk_1B0 = 0;
    self->unk_19C = 0;
    self->unk_1A0 = 0;
    self->unk_1A4 = 0;
    self->unk_1A8 = 0;
    self->type = 0;
    return self;
}

static __inline__ File *DefaultFile(File *self)
{
    func_001690A0(self);
    self->methods = D_00201EF8;
    self->type = 5;
    return self;
}

int func_0015AD80(File **file, int inMemory)
{
    File *created;

    if (!file) return 37;
    if (inMemory) {
        created = func_00138058(D_001B7E50->pool, 0x1A4, D_002015C0, 11682, 0, 0);
        if (created) MemoryFile(created);
        *file = created;
    } else if (D_001B8048) {
        created = func_00138058(D_001B7E50->pool, 0x1B4, D_002015C0, 11686, 0, 0);
        if (created) UserFile(created);
        *file = created;
    } else {
        created = func_00138058(D_001B7E50->pool, 0x1A0, D_002015C0, 11690, 0, 0);
        if (created) DefaultFile(created);
        *file = created;
    }
    if (!*file) return 43;
    return 0;
}
