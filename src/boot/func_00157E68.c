/* func_00157E68 -- 540 bytes.
 *
 * A function of the boot executable at 0x00157E68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Selects the output with the given id. An output already in use is kept if
 * it has the same id and freed otherwise. The table at 0x70C is created on first
 * use, then searched for a description with the id, and the output is created
 * from it. Returns 32 when the word at 0x10 is set, 43 when there is no memory
 * for the table, 67 when no description has the id, the error of a call that
 * failed, otherwise 0.
 */

typedef struct Output {
    char pad_00[0x94];
    int id;                 /* 0x94 */
    char pad_98[0x08];
    int field_A0;           /* 0xA0 */
} Output;

typedef struct Description {
    char pad_00[0x40];
    int id;                 /* 0x40 */
} Description;

typedef struct Pool Pool;
typedef struct Table Table;
typedef struct Entry Entry;

typedef struct System {
    char pad_000[0x10];
    int field_10;           /* 0x010 */
    int tableReady;         /* 0x014 */
    char pad_018[0x4D8];
    Output *output;         /* 0x4F0 */
    int outputId;           /* 0x4F4 */
    char pad_4F8[0x08];
    int field_500;          /* 0x500 */
    char pad_504[0x208];
    Table *table;           /* 0x70C */
    char field_710[0x100];  /* 0x710 */
    int field_810;          /* 0x810 */
} System;

typedef struct Globals {
    int field_00;
    Pool *pool;             /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern const char D_002015C0[];

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_00138FD8(Pool *pool, void *block, const char *file, int line, unsigned int type);
extern Table *func_0016D478(void *memory);
extern int func_0016D530(Table *table, System *system);
extern int func_0016D550(Table *table, const char *text);
extern int func_0016C500(Table *table);
extern int func_0016C858(Table *table, const Entry *entry, int *handle, unsigned int priority);
extern const Entry *func_00164028(void);
extern const Entry *func_00167338(void);
extern const Entry *func_00167038(void);
extern int func_0016C538(int *id);
extern int func_0016D780(Table *table, int *count);
extern int func_0016D888(Table *table, int index, unsigned int *handle);
extern int func_0016D988(Table *table, unsigned int handle, Description **description);
extern int func_0016D2A0(Table *table, Description *description, Output **output);

static __inline__ Table *NewTable(void)
{
    Table *table = func_00138058(D_001B7E50->pool, 684, D_002015C0, 3697, 0, 0);

    if (table != 0) {
        table = func_0016D478(table);
    }
    return table;
}

static __inline__ int CreateTable(System *self)
{
    int result;

    self->table = NewTable();
    if (self->table == 0) {
        return 43;
    }
    result = func_0016D530(self->table, self);
    if (result != 0) {
        return result;
    }
    func_0016D550(self->table, self->field_710);
    func_0016C500(self->table);
    func_0016C858(self->table, func_00164028(), &self->field_810, 300);
    func_0016C858(self->table, func_00167338(), 0, 500);
    func_0016C858(self->table, func_00167038(), 0, 2600);
    self->tableReady = 1;
    return 0;
}

int func_00157E68(System *self, int id)
{
    int result;
    int count;
    int i;

    if (self->field_10 != 0) {
        return 32;
    }
    if (self->output != 0) {
        if (id == self->outputId) {
            return 0;
        }
        func_00138FD8(D_001B7E50->pool, self->output, D_002015C0, 4346, 0);
    }
    if (self->tableReady == 0) {
        result = CreateTable(self);
        if (result != 0) {
            return result;
        }
    }
    result = func_0016D780(self->table, &count);
    if (result != 0) {
        return result;
    }
    if (id == 0) {
        func_0016C538(&id);
    }
    for (i = 0; i < count; i++) {
        unsigned int handle;
        Description *description = 0;

        if (func_0016D888(self->table, i, &handle) != 0) {
            continue;
        }
        if (func_0016D988(self->table, handle, &description) != 0) {
            continue;
        }
        if (description->id == id) {
            result = func_0016D2A0(self->table, description, &self->output);
            if (result != 0) {
                return result;
            }
            self->outputId = self->output->id;
            self->field_500 = self->output->field_A0;
            return 0;
        }
    }
    return 67;
}
