/* func_00102F60 -- 948 bytes.
 *
 * Draws the picture that turns on its axis: moves its angle on by one step, makes
 * its matrix, and sends one strip of four points with a texture. Stops at a
 * breakpoint when the packet fills its buffer of 64 quadwords or is larger.
 *
 * Reconstructed form, first: the matrix `spare` is never used. The retail stack
 * frame has 64 bytes that no instruction touches, between the matrices `tilted`
 * and `turned`.
 *
 * Reconstructed form, second: two checks with an empty body, one
 * before the loop over the strips and one at its start. The compiler removes both, so the retail code has no instruction for them. They
 * show in that loop: it loads the addresses of the three tables again for every
 * strip, although there is only one. Without the checks the compiler loads them
 * once, in front of the loop.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Packet {
    unsigned int *current;
    unsigned int *base;
    unsigned int *dmaTag;
    unsigned int *gifTag;
} Packet;

typedef struct Texture {
    int unk_00;
    int size;
    int unk_08;
    int width;
    int height;
    unsigned short bufferWidth;
    unsigned short unk_16;
    unsigned char format;
    char pad_19[7];
    unsigned long clamp;
    unsigned long tex0;
    unsigned long tex1;
    unsigned long alpha;
} Texture;

typedef union GifTag {
    unsigned long word[2];
    u128 all;
} GifTag;

typedef struct Vector {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) Vector;

typedef struct Matrix {
    Vector row[4];
} Matrix;

typedef struct ScreenPoint {
    int x;
    int y;
    int z;
    int w;
} __attribute__((aligned(16))) ScreenPoint;

typedef struct TexturePoint {
    unsigned int s;
    unsigned int t;
    int pad[2];
} TexturePoint;

typedef struct Scene {
    char pad_000[0x3E0];
    Matrix camera;
} Scene;

extern Texture D_001AA290;
extern float D_001AAD78;                /* tilt */
extern float D_001AAD7C;                /* angle */
extern float D_001AAD84;                /* position */
extern float D_001AAD88;
extern float D_001AAD8C;
extern Vector D_001AAD90[4];
extern TexturePoint D_001AADD0[4];
extern unsigned long D_001AAE10;        /* colour */
extern unsigned char D_001AAE18[1][4];
extern void *D_00206100;
extern void func_00102D78(ScreenPoint *out, Matrix *matrix, Vector *point);
extern void func_001011F8(void);
extern void sceDmaSend(void *channel, unsigned int address);
extern void func_00178518(Packet *packet, void *buffer);
extern void func_00178528(Packet *packet);
extern unsigned int *sceGifPkTerminate(Packet *packet);
extern unsigned int func_00178590(Packet *packet);
extern void sceGifPkEnd(Packet *packet, unsigned int code0, unsigned int code1, unsigned int option);
extern void func_00190FE0(int mode);
extern void sceGifPkCnt(Packet *packet, unsigned int code0, unsigned int code1, unsigned int option);
extern void sceGifPkOpenGifTag(Packet *packet, u128 tag);
extern void sceGifPkCloseGifTag(Packet *packet);
extern void sceGifPkAddGsData(Packet *packet, unsigned long data);
extern void sceGifPkAddGsAD(Packet *packet, unsigned int address, unsigned long data);
extern void func_001790F0(Matrix *out, Matrix *a, Matrix *b);
extern void func_00179998(Matrix *out);
extern void func_00179A68(Matrix *out, Matrix *in, float angle);
extern void func_00179B58(Matrix *out, Matrix *in, float angle);

/* Stops at a breakpoint, with the code that the retail holds. */
static __inline__ void EeBreak(void)
{
    __asm__ __volatile__("break 0,1");
}

static __inline__ void AddTexture(Packet *packet, TexturePoint *texture)
{
    sceGifPkAddGsData(packet, texture->s | ((unsigned long)texture->t << 32));
}

static __inline__ void AddPlace(Packet *packet, ScreenPoint *out)
{
    sceGifPkAddGsData(packet, out->x | ((long)out->y << 16) | ((long)out->z << 32));
}

static __inline__ void AddPoint(Packet *packet, ScreenPoint *out, Matrix *matrix, unsigned int index)
{
    AddTexture(packet, &D_001AADD0[index]);
    sceGifPkAddGsData(packet, 2);
    func_00102D78(out, matrix, &D_001AAD90[index]);
    AddPlace(packet, out);
}

static __inline__ void AddTextureState(Packet *packet, Texture *texture)
{
    sceGifPkAddGsData(packet, 1);
    sceGifPkAddGsData(packet, 0x3F);
    sceGifPkAddGsData(packet, texture->tex0);
    sceGifPkAddGsData(packet, 6);
    sceGifPkAddGsData(packet, texture->tex1);
    sceGifPkAddGsData(packet, 0x14);
    sceGifPkAddGsData(packet, texture->clamp);
    sceGifPkAddGsData(packet, 8);
    sceGifPkAddGsData(packet, texture->alpha);
}

void func_00102F60(Scene *self)
{
    Matrix unit;
    Matrix tilted;
    Matrix spare;
    Matrix turned;
    Matrix all;
    ScreenPoint point;
    Packet packet;
    u128 buffer[64];
    GifTag tag;
    unsigned int i;
    unsigned int next;
    unsigned int j;

    D_001AAD7C += 0.05f;
    if (D_001AAD7C >= 3.1415927f) D_001AAD7C -= 6.2831855f;
    func_00179998(&unit);
    func_00179B58(&tilted, &unit, D_001AAD78);
    func_00179A68(&turned, &tilted, D_001AAD7C);
    turned.row[3].x = D_001AAD84;
    turned.row[3].y = D_001AAD88;
    turned.row[3].z = D_001AAD8C;
    func_001790F0(&all, &self->camera, &turned);
    func_00178518(&packet, buffer);
    func_00178528(&packet);
    sceGifPkCnt(&packet, 0, 0, 0);
    tag.word[0] = 0x1000000000008000UL;
    tag.word[1] = 14;
    sceGifPkOpenGifTag(&packet, tag.all);
    AddTextureState(&packet, &D_001AA290);
    sceGifPkAddGsData(&packet, 0x34);
    sceGifPkAddGsData(&packet, 1);
    sceGifPkAddGsData(&packet, 0x1A);
    sceGifPkAddGsData(&packet, 0x30000);
    sceGifPkAddGsData(&packet, 0x47);
    sceGifPkAddGsAD(&packet, 8, 0);
    sceGifPkAddGsData(&packet, 0x14);
    sceGifPkAddGsData(&packet, 0);
    sceGifPkAddGsData(&packet, D_001AAE10);
    sceGifPkAddGsData(&packet, 1);
    i = 0;
    /* Nothing was put into the packet, although there is a texture. */
    if (packet.current == packet.base && (float)D_001AA290.width > 0.0f) {
    }
    for (; i < 1; i = next) {
        Matrix *matrix;

        /* There is no such strip, and the picture lies in front of the camera. */
        if (i >= 1 && turned.row[3].z > 0.0f) {
        }
        matrix = &all;
        for (j = 0, next = i + 1; j < 4; j++) {
            Packet *out = &packet;

            AddPoint(&packet, &point, matrix, D_001AAE18[i][j]);
            if (j < 2) {
                sceGifPkAddGsData(out, 0xD);
            } else {
                sceGifPkAddGsData(out, 5);
            }
        }
    }

    sceGifPkAddGsData(&packet, 0x70000);
    sceGifPkAddGsData(&packet, 0x47);
    sceGifPkCloseGifTag(&packet);
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkTerminate(&packet);
    if (func_00178590(&packet) >= 64) EeBreak();
    func_00190FE0(0);
    sceDmaSend(D_00206100, (unsigned int)packet.base & 0x0FFFFFFF);
    func_001011F8();
}
