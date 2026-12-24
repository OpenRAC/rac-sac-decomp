/* func_00158BB0 -- 400 bytes.
 *
 * A function of the boot executable at 0x00158BB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the entries of one of the three lists of the system's table, chosen by
 * kind (0, 1 or 2). It first creates the table at 0x70C when that has not been
 * done yet: the table gets the system and the text at 0x710, and three built-in
 * entries with the numbers 300, 500 and 2600. Returns 37 without a
 * place for the count or for another kind, 43 when there is no memory for the
 * table, the error of func_0016D530 if there is one, otherwise 0.
 */

typedef struct Pool Pool;
typedef struct Table Table;
typedef struct Entry Entry;

typedef struct {
    int field_00;
    Pool *pool;             /* 0x04 */
} Global;

typedef struct {
    char pad_000[0x14];
    int tableReady;         /* 0x014 */
    char pad_018[0x6F4];
    Table *table;           /* 0x70C */
    char field_710[0x100];  /* 0x710 */
    int field_810;          /* 0x810 */
} System;

extern Global *D_001B7E50;
extern const char D_002015C0[];

extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern const Entry *func_00164028(void);
extern const Entry *func_00167038(void);
extern const Entry *func_00167338(void);
extern int func_0016C500(Table *table);
extern int func_0016C858(Table *table, const Entry *entry, int *handle, unsigned int priority);
extern Table *func_0016D478(void *memory);
extern int func_0016D530(Table *table, System *system);
extern int func_0016D550(Table *table, const char *text);
extern int func_0016D6F0(Table *table, int *count);
extern int func_0016D738(Table *table, int *count);
extern int func_0016D780(Table *table, int *count);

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

int func_00158BB0(System *self, int kind, int *count)
{
    if (!count) return 37;
    if (!self->tableReady) {
        int result = CreateTable(self);
        if (result) return result;
    }
    switch (kind) {
    case 0:
        func_0016D780(self->table, count);
        break;
    case 1:
        func_0016D6F0(self->table, count);
        break;
    case 2:
        func_0016D738(self->table, count);
        break;
    default:
        return 37;
    }
    return 0;
}
