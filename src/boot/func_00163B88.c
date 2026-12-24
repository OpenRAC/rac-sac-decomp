/* func_00163B88 -- 204 bytes.
 *
 * A function of the boot executable at 0x00163B88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases a stream: calls its close callback, closes and frees its file, frees
 * the block at 0x40 when field 0x44 is 8, releases the list, and returns
 * the result of func_0014A578 for the stream.
 */

typedef struct File File;
typedef struct Node Node;

typedef struct System {
    int unk_00;
    void *pool; /* 0x04 */
} System;

typedef struct PluginState {
    char unk_00[0x14];
} PluginState;

typedef struct Stream {
    char pad_00[0x1C];
    PluginState plugin;                      /* 0x1C */
    void *readCallback;                      /* 0x30 */
    char pad_34[0xC];
    void *field_40;                          /* 0x40 */
    int field_44;                            /* 0x44 */
    char pad_48[0x14];
    int (*close)(PluginState *plugin);       /* 0x5C */
    char pad_60[0x98];
    Node *list;                              /* 0xF8 */
    File *file;                              /* 0xFC */
} Stream;

extern System *D_001B7E50;
extern const char D_00201B00[];

extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);
extern int func_0014A578(Stream *self);
extern int func_00167A40(File *file);
extern int func_0016A0E8(Node *list);

int func_00163B88(Stream *self)
{
    if (self->close != 0) {
        self->close(&self->plugin);
    }
    if (self->file != 0) {
        func_00167A40(self->file);
        func_00138FD8(D_001B7E50->pool, self->file, D_00201B00, 44, 0);
        self->file = 0;
    }
    if (self->field_40 != 0 && self->field_44 == 8) {
        func_00138FD8(D_001B7E50->pool, self->field_40, D_00201B00, 50, 0);
        self->field_40 = 0;
    }
    if (self->list != 0) {
        func_0016A0E8(self->list);
        self->list = 0;
    }
    return func_0014A578(self);
}
