struct Vif1Packet {
    unsigned int *cursor;
};

unsigned int *sceVif1PkReserve(struct Vif1Packet *packet, unsigned int words)
{
    unsigned int *first = packet->cursor;

    packet->cursor = first + words;
    return first;
}
