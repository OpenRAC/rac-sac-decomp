/* Splash_Translate__FPC4VEC3 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every active splash drop by an offset.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Splash {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0x1C];
    struct Splash *next;            /* 0x28 */
} Splash;

typedef struct SplashList {
    Splash *head;                   /* 0x00 */
} SplashList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    SplashList *list;               /* 0x0C */
} ACTOR_Block;

extern unsigned char D_L01_0026CB99;
extern ACTOR_Block *D_L01_003B2AF8;

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void Splash_Translate__FPC4VEC3(const VEC3 *offset)
{
    ACTOR_Block *block;
    Splash *p;

    if (D_L01_0026CB99) {
        for (block = D_L01_003B2AF8; block != 0; block = block->next) {
            for (p = block->list->head; p != 0; p = p->next) {
                Add(&p->pos, offset);
            }
        }
    }
}
