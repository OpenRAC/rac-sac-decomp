/* func_00194530 -- 64 bytes.
 *
 * A function of the boot executable at 0x00194530; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the client packet with the given number, or the next packet of the
 * response ring when there is no such packet.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED4048.c.
 */

struct SifResponsePacket {
    unsigned int words[16];
};

struct SifRpcData {
    unsigned char before_client_packets[0x1C];
    struct SifResponsePacket *client_packets;
    int client_packet_count;
};

extern struct SifResponsePacket *func_00194500(struct SifRpcData *rpc);

struct SifResponsePacket *func_00194530(struct SifRpcData *rpc, int packet)
{
    if (packet < 0 || packet >= rpc->client_packet_count)
        return func_00194500(rpc);
    return &rpc->client_packets[packet];
}
