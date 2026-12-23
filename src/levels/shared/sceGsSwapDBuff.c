/* sceGsSwapDBuff -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the display and drawing environments of one side of a double buffer.
 */

typedef struct {
    unsigned char u[0x28];
} sceGsDispEnv;

typedef struct {
    unsigned char u[0xF0];
} DrawPacket;

typedef struct {
    sceGsDispEnv disp[2];
    DrawPacket draw0;
    DrawPacket draw1;
} sceGsDBuff;

extern void sceGsPutDispEnv(sceGsDispEnv *);
extern int sceGsPutDrawEnv(DrawPacket *);

int sceGsSwapDBuff(sceGsDBuff *db, int id)
{
    int result;

    id &= 1;
    sceGsPutDispEnv(&db->disp[id]);
    if (id) {
        result = sceGsPutDrawEnv(&db->draw1);
    } else {
        result = sceGsPutDrawEnv(&db->draw0);
    }
    return result;
}
