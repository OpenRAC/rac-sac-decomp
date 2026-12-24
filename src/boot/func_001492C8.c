/* func_001492C8 -- 176 bytes.
 *
 * A function of the boot executable at 0x001492C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs or destroys the static objects of one source file when the priority
 * is 0xFFFF. The destruction stores three method tables of the large object and
 * calls func_00138AC0 for its part at offset 0x94C. The second function makes a
 * list node that points to itself and has no data.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;

typedef struct Global {
    char pad_00[40];
    Node node;              /* 0x28 */
    int unk_34;             /* 0x34 */
} Global;

typedef struct System {
    char pad_000[0x94C];
    char unk_94C[0x390];    /* 0x94C */
    const void *methods_CDC;    /* 0xCDC */
    char pad_CE0[0x144];
    const void *methods_E24;    /* 0xE24 */
    char pad_E28[0x48];
    const void *methods_E70;    /* 0xE70 */
} System;

extern Global D_00288FE8;
extern System D_00289040;
extern char D_00289EB8[];
extern const char D_00200A60[];
extern const char D_00200A80[], D_002010C0[], D_002017C0[];
extern void func_0013DA78(Node *node);
extern void func_00149378(Global *self);
extern System *func_00157B20(System *self);
extern void *func_00138B80(void *self);
extern void func_00138AC0(void *self, const char *file, int line);

static __inline__ void ConstructGlobal(Global *self)
{
    func_0013DA78(&self->node);
    func_00149378(self);
}

static __inline__ void DestroySystem(System *self)
{
    self->methods_E70 = D_00200A80;
    self->methods_E24 = D_002017C0;
    self->methods_CDC = D_002010C0;
    func_00138AC0(self->unk_94C, D_00200A60, 0);
}

void func_001492C8(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF) {
        if (initialize) {
            ConstructGlobal(&D_00288FE8);
            func_00157B20(&D_00289040);
            func_00138B80(D_00289EB8);
        } else {
            DestroySystem(&D_00289040);
        }
    }
}

void func_00149368(Node *self)
{
    self->next = self;
    self->prev = self;
    self->data = 0;
}
