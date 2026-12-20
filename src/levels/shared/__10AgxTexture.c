/* __10AgxTexture -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the texture record: clears a five-entry table of 16-byte
 * records (masking the flag word of each), clears the header words and
 * returns the object.
 */

typedef struct AgxTextureEntry {
    unsigned int w00;            /* 0x00 */
    unsigned short h04;          /* 0x04 */
    unsigned short h06;          /* 0x06 */
    unsigned short h08;          /* 0x08 */
    unsigned short h0A;          /* 0x0A */
    unsigned int flags : 16;     /* 0x0C */
    unsigned int b0E : 8;        /* 0x0E */
    unsigned int f07 : 7;        /* 0x0F */
    unsigned int f00 : 1;        /* 0x0F */
} AgxTextureEntry;

typedef struct AgxTexture {
    unsigned long long q00;      /* 0x00 */
    unsigned long long q08;      /* 0x08 */
    unsigned long long q10;      /* 0x10 */
    unsigned long long q18;      /* 0x18 */
    AgxTextureEntry entries[5];  /* 0x20 */
    unsigned short h70;          /* 0x70 */
    unsigned short h72;          /* 0x72 */
    unsigned char b74;           /* 0x74 */
    unsigned char b75;           /* 0x75 */
    unsigned char b76;           /* 0x76 */
    unsigned char b77;           /* 0x77 */
} AgxTexture;

AgxTexture *__10AgxTexture(AgxTexture *self)
{
    AgxTextureEntry *e = self->entries;
    int i;

    for (i = 4; i != -1; i--) {
        e->flags = 0;
        e->b0E = 0;
        e->w00 = 0;
        e->h04 = 0;
        e->h06 = 0;
        e->h08 = 0;
        e->f07 = 0;
        e->f00 = 0;
        e->h0A = 0;
        e++;
    }
    self->q10 = 0xFD500000160ULL;
    self->h70 = 0;
    self->h72 = 0;
    self->b74 = 0;
    self->b75 = 0;
    self->b76 = 0;
    self->b77 = 0;
    self->q00 = 0;
    self->q08 = 0;
    self->q18 = 0;
    return self;
}
