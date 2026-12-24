/* func_00163AA8 -- 36 bytes.
 *
 * A function of the boot executable at 0x00163AA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes the system of the stream the current one, stores the second argument in
 * field 0x44, clears three fields and returns 0.
 */

typedef struct System System;
typedef struct Node Node;

typedef struct Stream {
    char pad_00[0x14];
    System *system;                          /* 0x14 */
    char pad_18[0x4];
    int field_1C;                            /* 0x1C */
    int field_20;                            /* 0x20 */
    char pad_24[0x20];
    int field_44;                            /* 0x44 */
    char pad_48[0xB0];
    Node *list;                              /* 0xF8 */
} Stream;

extern System *D_001B7E50;

int func_00163AA8(Stream *self, int value)
{
    D_001B7E50 = self->system;
    self->field_44 = value;
    self->list = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    return 0;
}
