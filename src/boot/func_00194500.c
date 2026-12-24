/* func_00194500 -- 48 bytes.
 *
 * A function of the boot executable at 0x00194500; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes the next packet of the response ring of the remote-call state. The
 * cursor is reduced modulo the number of packets and then moved past the
 * packet that is returned.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED4018.c.
 */

struct SifRequest;
struct SifQueue;

struct SifResponsePacket {
    unsigned int words[16];
};

struct SifRpcData {
    int next_request_id;
    struct SifRequest *requests;
    int request_count;
    unsigned char unknown_0c[8];
    struct SifResponsePacket *response_ring;
    int response_count;
    struct SifResponsePacket *client_packets;
    int client_packet_count;
    int response_cursor;
    struct SifQueue *queue_head;
};

struct SifResponsePacket *func_00194500(struct SifRpcData *rpc)
{
    int slot = rpc->response_cursor % rpc->response_count;
    struct SifResponsePacket *packet = &rpc->response_ring[slot];
    rpc->response_cursor = slot + 1;
    return packet;
}
