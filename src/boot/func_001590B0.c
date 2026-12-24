/* func_001590B0 -- 424 bytes.
 *
 * A function of the boot executable at 0x001590B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Chooses the output of the system by its handle. It releases the output there
 * is, finds the description in the system's table and creates the new output
 * from it, then copies two values of the output into the system. It
 * first creates the table at 0x70C when that has not been
 * done yet: the table gets the system and the text at 0x710, and three built-in
 * entries with the numbers 300, 500 and 2600.
 * Returns 32 when the system is already initialized, 43 when there is no memory
 * for the table, the error of a call that failed, otherwise 0.
 * The result is set to 0 at the start although every use sets it again, as the
 * original instructions show.
 */

typedef struct Pool Pool;
typedef struct Table Table;
typedef struct Entry Entry;

typedef struct {
    int field_00;
    Pool *pool;             /* 0x04 */
} Global;

typedef struct Description Description;

typedef struct {
    char pad_00[0x94];
    int field_94;           /* 0x94 */
    char pad_98[0x8];
    int field_A0;           /* 0xA0 */
} Output;

typedef struct {
    char pad_000[0x10];
    int initialized;        /* 0x010 */
    int tableReady;         /* 0x014 */
    char pad_018[0x4D8];
    Output *output;         /* 0x4F0 */
    int field_4F4;          /* 0x4F4 */
    char pad_4F8[0x8];
    int field_500;          /* 0x500 */
    char pad_504[0x208];
    Table *table;           /* 0x70C */
    char field_710[0x100];  /* 0x710 */
    int field_810;          /* 0x810 */
} System;

extern Global *D_001B7E50;
extern const char D_002015C0[];

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_00138FD8(Pool *pool, void *block, const char *file, int line, unsigned int type);
extern const Entry *func_00164028(void);
extern const Entry *func_00167038(void);
extern const Entry *func_00167338(void);
extern int func_0016C500(Table *table);
extern int func_0016C858(Table *table, const Entry *entry, int *handle, unsigned int priority);
extern Table *func_0016D478(void *memory);
extern int func_0016D530(Table *table, System *system);
extern int func_0016D550(Table *table, const char *text);
extern int func_0016D2A0(Table *table, Description *description, Output **output);
extern int func_0016D988(Table *table, unsigned int handle, Description **found);

static __inline__ Table *NewTable(void)
{
    void *memory = func_00138058(D_001B7E50->pool, 0x2AC, D_002015C0, 3697, 0, 0);
    if (memory) memory = func_0016D478(memory);
    return memory;
}

static __inline__ int CreateTable(System *self)
{
    int result;

    self->table = NewTable();
    if (!self->table) return 43;
    result = func_0016D530(self->table, self);
    if (result) return result;
    func_0016D550(self->table, self->field_710);
    func_0016C500(self->table);
    func_0016C858(self->table, func_00164028(), &self->field_810, 300);
    func_0016C858(self->table, func_00167338(), 0, 500);
    func_0016C858(self->table, func_00167038(), 0, 2600);
    self->tableReady = 1;
    return 0;
}

int func_001590B0(System *self, unsigned int handle)
{
    Description *description = 0;
    int result = 0;

    if (self->initialized) return 32;
    if (self->output) func_00138FD8(D_001B7E50->pool, self->output, D_002015C0, 5970, 0);
    if (!self->tableReady) {
        result = CreateTable(self);
        if (result) return result;
    }
    result = func_0016D988(self->table, handle, &description);
    if (result) return result;
    result = func_0016D2A0(self->table, description, &self->output);
    if (result) return result;
    self->field_4F4 = self->output->field_94;
    self->field_500 = self->output->field_A0;
    return 0;
}
