/* func_00157B20 -- 840 bytes.
 *
 * A function of the boot executable at 0x00157B20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the system object: its members in order, then the default values,
 * eight pairs of coordinates, mode 2 and the default settings. Returns the
 * object.
 */

typedef struct Node {
    int field_00[3];
} Node;                         /* 0x0C */

typedef struct Object {
    Node node;                  /* 0x00 */
    int field_0C;               /* 0x0C */
} Object;                       /* 0x10 */

typedef struct Block {
    char pad_00[0x38];
} Block;                         /* 0x38 */

typedef struct Item {
    char pad_00[0x74];
} Item;                      /* 0x74 */

typedef struct Unit {
    Node node;                  /* 0x00 */
    char pad_0C[0x1C];
    Node link;                  /* 0x28 */
    char pad_34[0x08];
    float field_3C;             /* 0x3C */
    float field_40;             /* 0x40 */
    float field_44;             /* 0x44 */
    float field_48;             /* 0x48 */
    float field_4C;             /* 0x4C */
    float field_50;             /* 0x50 */
    float field_54;             /* 0x54 */
    float field_58;             /* 0x58 */
    char pad_5C[0x08];
    void *vtable;               /* 0x64 */
    int pad_68;
} Unit;                         /* 0x6C */

typedef struct Settings {
    int field_00;               /* 0x00 */
    int field_04;               /* 0x04 */
    int field_08;               /* 0x08 */
    int field_0C;               /* 0x0C */
    int field_10;               /* 0x10 */
    char pad_14[0x0C];
    int field_20;               /* 0x20 */
    float field_24;             /* 0x24 */
    float field_28;             /* 0x28 */
    float field_2C;             /* 0x2C */
    float field_30;             /* 0x30 */
    int field_34;               /* 0x34 */
    int field_38;               /* 0x38 */
    int field_3C;               /* 0x3C */
} Settings;                     /* 0x40 */

typedef struct System {
    char pad_000[0x10];
    int field_010;              /* 0x010 */
    int field_014;              /* 0x014 */
    int field_018;              /* 0x018 */
    int field_01C;
    char field_020[0x138];      /* 0x020 */
    int field_158;              /* 0x158 */
    int field_15C;
    char field_160[0x1C0];      /* 0x160 */
    char field_320[0x1C0];      /* 0x320 */
    Object field_4E0;           /* 0x4E0 */
    int field_4F0;              /* 0x4F0 */
    int field_4F4;              /* 0x4F4 */
    int field_4F8;              /* 0x4F8 */
    int field_4FC;              /* 0x4FC */
    int field_500;              /* 0x500 */
    int field_504;              /* 0x504 */
    int field_508;              /* 0x508 */
    int field_50C;              /* 0x50C */
    int field_510;              /* 0x510 */
    int field_514;              /* 0x514 */
    int field_518;              /* 0x518 */
    int field_51C;              /* 0x51C */
    int field_520;
    int field_524;
    Item items[4];        /* 0x528 */
    int field_6F8;              /* 0x6F8 */
    float field_6FC;            /* 0x6FC */
    float field_700;            /* 0x700 */
    float field_704;            /* 0x704 */
    int field_708;
    int field_70C;              /* 0x70C */
    char field_710[0x100];      /* 0x710 */
    unsigned int field_810;     /* 0x810 */
    unsigned int field_814;     /* 0x814 */
    unsigned int field_818;     /* 0x818 */
    Settings settings;          /* 0x81C */
    int field_85C;
    int field_860;              /* 0x860 */
    Block block1;                 /* 0x864 */
    int field_89C;              /* 0x89C */
    int field_8A0;
    int field_8A4;              /* 0x8A4 */
    int field_8A8;              /* 0x8A8 */
    int field_8AC;              /* 0x8AC */
    int field_8B0;              /* 0x8B0 */
    int field_8B4;              /* 0x8B4 */
    int field_8B8;              /* 0x8B8 */
    int field_8BC;              /* 0x8BC */
    int field_8C0;
    Unit unit;                  /* 0x8C4 */
    Node field_930;             /* 0x930 */
    Node field_93C;             /* 0x93C */
    int field_948;              /* 0x948 */
    int field_94C;              /* 0x94C */
    int field_950;              /* 0x950 */
    char pad_954[0x18];
    char field_96C[0x10];       /* 0x96C */
    int field_97C;              /* 0x97C */
    int field_980;              /* 0x980 */
    char pad_984[0x104];
    char field_A88[0x258];      /* 0xA88 */
    Node field_CE0;             /* 0xCE0 */
    char pad_CEC[0x08];
    Node field_CF4;             /* 0xCF4 */
    char field_D00[0x138];      /* 0xD00 */
    Block block2;                 /* 0xE38 */
    void *vtable;               /* 0xE70 */
} System;

extern char D_00200A80[];
extern char D_00200628[];

extern void func_0013DA78(void *node);
extern void *func_0014E898(void *object);
extern void *func_00143DF8(void *object);
extern void func_00145588(void *object);
extern void *func_0016A090(void *item);
extern void *func_0015D060(void *block);
extern void *func_0015D508(void *object);
extern void *func_0014B520(void *object);
extern void *func_0015CDD8(void *object);
extern int func_0015A0F0(System *self, unsigned int index, float x, float y, int active);
extern int func_00158800(System *self, int mode);
extern void *func_001848AC(void *dst, int value, unsigned int size);

static __inline__ void ConstructObject(Object *object)
{
    func_0013DA78(&object->node);
    func_00145588(object);
}

static __inline__ void ConstructItems(Item *item)
{
    int i;

    for (i = 3; i != -1; i--) {
        func_0016A090(item);
        item++;
    }
}

static __inline__ void ConstructUnit(Unit *unit)
{
    func_0013DA78(&unit->node);
    unit->vtable = D_00200628;
    func_0013DA78(&unit->link);
    unit->field_40 = 1.0f;
    unit->field_3C = 1.0f;
    unit->field_58 = 1.0f;
    unit->field_54 = 1.0f;
    unit->field_48 = 0.0f;
    unit->field_44 = 0.0f;
    unit->field_50 = 1.0f;
    unit->field_4C = 1.0f;
}

System *func_00157B20(System *self)
{
    func_0013DA78(self);
    self->vtable = D_00200A80;
    func_0014E898(self->field_020);
    func_00143DF8(self->field_160);
    func_00143DF8(self->field_320);
    ConstructObject(&self->field_4E0);
    ConstructItems(self->items);
    func_0015D060(&self->block1);
    ConstructUnit(&self->unit);
    func_0013DA78(&self->field_930);
    func_0013DA78(&self->field_93C);
    self->field_94C = 0;
    self->field_950 = 0;
    func_0015D508(self->field_96C);
    func_0014B520(self->field_A88);
    func_0013DA78(&self->field_CE0);
    func_0013DA78(&self->field_CF4);
    func_0015CDD8(self->field_D00);
    func_0015D060(&self->block2);

    self->field_010 = 0;
    self->field_014 = 0;
    self->field_4F4 = 0;
    self->field_4F0 = 0;
    self->field_510 = 0;
    self->field_018 = 0;
    self->field_158 = 0;
    self->field_70C = 0;
    self->field_89C = 0;
    self->field_8B8 = 0;
    self->field_860 = 0;
    self->field_8A8 = 0;
    self->field_8B0 = 0;
    self->field_8BC = 0;
    self->field_508 = 0;
    self->field_97C = 0x4000;
    self->field_980 = 8;
    self->field_8A4 = 64;
    self->field_8AC = 1000;
    self->field_8B4 = 1000;
    self->field_518 = 1024;
    self->field_51C = 4096;
    self->field_504 = 6;

    func_0015A0F0(self, 0, -1.0f, 1.0f, 1);
    func_0015A0F0(self, 1, 1.0f, 1.0f, 1);
    func_0015A0F0(self, 2, 0.0f, 1.0f, 1);
    func_0015A0F0(self, 3, 0.0f, 0.0f, 1);
    func_0015A0F0(self, 4, -1.0f, -1.0f, 1);
    func_0015A0F0(self, 5, 1.0f, -1.0f, 1);
    func_0015A0F0(self, 6, -1.0f, 0.0f, 1);
    func_0015A0F0(self, 7, 1.0f, 0.0f, 1);

    self->field_4F8 = 2;
    func_00158800(self, 2);

    self->field_500 = 0;
    self->field_50C = 0;
    self->field_514 = 0;
    self->field_4FC = 48000;
    self->field_948 = 1;
    self->field_6F8 = 1;
    self->field_6FC = 1.0f;
    self->field_700 = 1.0f;
    self->field_704 = 1.0f;
    func_001848AC(self->field_710, 0, 256);

    self->settings.field_24 = 180.0f;
    self->settings.field_28 = 360.0f;
    self->settings.field_2C = 4000.0f;
    self->settings.field_30 = 0.0f;
    self->settings.field_34 = 32;
    self->settings.field_38 = 400;
    self->settings.field_0C = 0;
    self->settings.field_08 = 0;
    self->settings.field_04 = 0;
    self->settings.field_10 = 0;
    self->settings.field_20 = 0;
    self->field_818 = 0xFFFFFFFF;
    self->field_810 = 0xFFFFFFFF;
    self->field_814 = 0xFFFFFFFF;
    return self;
}
