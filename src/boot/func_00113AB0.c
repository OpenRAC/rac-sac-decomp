struct Entry {
    unsigned int tag;
    const void *data;
};

extern struct Entry D_002864B0[];

const void *func_00113AB0(unsigned int index)
{
    return D_002864B0[index].data;
}
