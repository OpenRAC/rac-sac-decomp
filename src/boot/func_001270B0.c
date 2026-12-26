/* func_001270B0 -- 2120 bytes.
 *
 * Copies a memory area forward. Above 23 bytes it aligns the destination to
 * 16 bytes and then copies quadwords, with three variants for a source that
 * is equally aligned, on 8 bytes, or not aligned; long copies ask the data
 * cache for data ahead.
 *
 * One variable, end, holds three values one after the other: how far the target is
 * past a boundary, the number of bytes up to the next one, and the address where
 * a loop stops. The retail code keeps them all in $s3, and no form with a
 * variable for each value matches.
 *
 * SYSTEM BLOCK: the ld of the quadword copies, all sq but one, the halves of the
 * unaligned loads, the request to the data cache and two pairs of empty
 * instructions are statements of their own. The compiler puts pcpyld operations
 * between its own ld and the step of the source pointer between its own sq, which
 * the retail code does not. It also keeps the two halves of its own unaligned load
 * together, where the retail code mostly has other instructions between them;
 * docs/system-blocks.md has the evidence.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/radmemcpy.c.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    unsigned long value;
} __attribute__((packed)) UnalignedLong;

typedef struct {
    unsigned int value;
} __attribute__((packed)) UnalignedWord;

/* Loads 64 bits. */
static __inline__ unsigned long EeLoadLong(const void *from)
{
    unsigned long result;

    __asm__("ld %0,%1" : "=r"(result) : "m"(*(const unsigned long *)from));
    return result;
}

/* A quadword from two 64-bit registers. */
static __inline__ u128 EePcpyld(unsigned long high, unsigned long low)
{
    u128 result;

    __asm__("pcpyld %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

/* Replaces the low 64 bits of a quadword. */
static __inline__ u128 EeLoadLowLong(u128 quad, const void *from)
{
    __asm__("ld %0,%1" : "=r"(quad) : "m"(*(const unsigned long *)from), "0"(quad));
    return quad;
}

/* The two halves of a word at any address. */
static __inline__ unsigned int EeLoadWordLeft(const void *from)
{
    unsigned int result;

    __asm__("lwl %0,%1" : "=r"(result) : "m"(*(const unsigned int *)((const char *)from + 3)));
    return result;
}

static __inline__ unsigned int EeLoadWordRight(const void *from, unsigned int result)
{
    __asm__("lwr %0,%1" : "=r"(result) : "m"(*(const unsigned int *)from), "0"(result));
    return result;
}

/* The two halves of 64 bits at any address. */
static __inline__ unsigned long EeLoadLongLeft(const unsigned char *from, int offset)
{
    unsigned long result;

    __asm__("ldl %0,%1" : "=r"(result) : "m"(*(const unsigned long *)(from + offset + 7)));
    return result;
}

static __inline__ unsigned long EeLoadLongRight(const unsigned char *from, int offset,
                                                unsigned long result)
{
    __asm__("ldr %0,%1" : "=r"(result) : "m"(*(const unsigned long *)(from + offset)), "0"(result));
    return result;
}

/* Asks the data cache for an address. */
static __inline__ void EePrefetch(const void *from)
{
    __asm__ __volatile__("pref 0,%0" : : "m"(*(const unsigned char *)from));
}

/* Two empty instructions. They put the start of a loop on a multiple of sixteen; the
 * compiler aligns a loop to eight only. */
static __inline__ void EeNopPair(void)
{
    __asm__ __volatile__("nop\n\tnop");
}

/* Stores one quadword. */
static __inline__ void EeStoreQuad(void *to, u128 value)
{
    __asm__("sq %1,%0" : "=m"(*(u128 *)to) : "r"(value));
}

/* Loads a word from any address. */
static __inline__ unsigned int LoadWord(const void *from)
{
    return EeLoadWordRight(from, EeLoadWordLeft(from));
}

/* Loads 64 bits from any address. */
static __inline__ unsigned long LoadLong(const unsigned char *from, int offset)
{
    return EeLoadLongRight(from, offset, EeLoadLongLeft(from, offset));
}

void func_001270B0(void *destination, const void *source, unsigned int count)
{
    unsigned char *dst = destination;
    const unsigned char *src = source;
    unsigned int end; /* an address */

    if (count < 24) {
        end = (unsigned int)src + (count & ~7u);
        count &= 7;
        while ((unsigned int)src != end) {
            ((UnalignedLong *)dst)->value = LoadLong(src, 0);
            src += 8;
            dst += 8;
        }
        if (count & 4) {
            count -= 4;
            ((UnalignedWord *)dst)->value = LoadWord(src);
            /* the group keeps these two steps here, as in retail; without it the compiler joins the first
             * one with the same step at the end of the function. */
            do {
                dst += 4;
                src += 4;
            } while (0);
        }
        goto last_bytes;
    }
    if (((unsigned int)dst & 15) == 0) {
        if (((unsigned int)src & 15) == 0)
            goto source_16;
        if (((unsigned int)src & 7) == 0)
            goto source_8;
        goto source_1;
    }
    end = (unsigned int)dst & 3;
    if (end != 0) {
        end = 4 - end;
        count -= end;
        end += (unsigned int)src;
        do {
            *dst++ = *src++;
        } while ((unsigned int)src != end);
    }
    if ((unsigned int)dst & 4) {
        *(unsigned int *)dst = LoadWord(src);
        count -= 4;
        src += 4;
        dst += 4;
    }
    if (((unsigned int)dst & 15) == ((unsigned int)src & 15)) {
        if ((unsigned int)dst & 8) {
            *(unsigned long *)dst = *(const unsigned long *)src;
            count -= 8;
            src += 8;
            dst += 8;
        }
    source_16:
        if (count >= 0x1200) {
            end = (unsigned int)src + (count & ~127u);
            count &= 127;
            EeNopPair();
            do {
                u128 q0, q1, q2, q3, q4, q5, q6, q7;

                EePrefetch(src + 0xC0);
                q0 = *(const u128 *)src;
                q1 = ((const u128 *)src)[1];
                q2 = ((const u128 *)src)[2];
                q3 = ((const u128 *)src)[3];
                q4 = ((const u128 *)src)[4];
                q5 = ((const u128 *)src)[5];
                q6 = ((const u128 *)src)[6];
                q7 = ((const u128 *)src)[7];
                EeStoreQuad(dst, q0);
                EeStoreQuad((u128 *)dst + 1, q1);
                EeStoreQuad((u128 *)dst + 2, q2);
                EeStoreQuad((u128 *)dst + 3, q3);
                EeStoreQuad((u128 *)dst + 4, q4);
                EeStoreQuad((u128 *)dst + 5, q5);
                EeStoreQuad((u128 *)dst + 6, q6);
                EeStoreQuad((u128 *)dst + 7, q7);
                src += 128;
                dst += 128;
            } while ((unsigned int)src != end);
        }
        end = (unsigned int)src + (count & ~63u);
        count &= 63;
        while ((unsigned int)src != end) {
            u128 q0, q1, q2, q3;

            q0 = *(const u128 *)src;
            q1 = ((const u128 *)src)[1];
            q2 = ((const u128 *)src)[2];
            q3 = ((const u128 *)src)[3];
            EeStoreQuad(dst, q0);
            EeStoreQuad((u128 *)dst + 1, q1);
            EeStoreQuad((u128 *)dst + 2, q2);
            EeStoreQuad((u128 *)dst + 3, q3);
            src += 64;
            dst += 64;
        }
        if (count & 32) {
            u128 q0, q1;

            /* the group keeps the count behind the copy, as in retail; without it the compiler moves the
             * count between the two loads. */
            do {
                q0 = *(const u128 *)src;
                q1 = ((const u128 *)src)[1];
                EeStoreQuad(dst, q0);
                EeStoreQuad((u128 *)dst + 1, q1);
            } while (0);
            count -= 32;
            dst += 32;
            src += 32;
        }
        if (count & 16) {
            u128 q0;

            count -= 16;
            q0 = *(const u128 *)src;
            EeStoreQuad(dst, q0);
            src += 16;
            dst += 16;
        }
    } else {
        if ((unsigned int)src & 7)
            goto unaligned;
        if ((unsigned int)dst & 8) {
            *(unsigned long *)dst = *(const unsigned long *)src;
            count -= 8;
            src += 8;
            dst += 8;
        }
    source_8:
        if (count >= 0x1200) {
            end = (unsigned int)src + (count & ~127u);
            count &= 127;
            do {
                unsigned long h0, h1, h2, h3, h4, h5, h6, h7;
                u128 q0, q1, q2, q3, q4, q5, q6, q7;

                EePrefetch(src + 0xC0);
                h0 = EeLoadLong(src + 8);
                h1 = EeLoadLong(src + 24);
                h2 = EeLoadLong(src + 40);
                h3 = EeLoadLong(src + 56);
                h4 = EeLoadLong(src + 72);
                h5 = EeLoadLong(src + 88);
                h6 = EeLoadLong(src + 104);
                h7 = EeLoadLong(src + 120);
                q0 = EePcpyld(h0, h0);
                q1 = EePcpyld(h1, h1);
                q2 = EePcpyld(h2, h2);
                q3 = EePcpyld(h3, h3);
                q4 = EePcpyld(h4, h4);
                q5 = EePcpyld(h5, h5);
                q6 = EePcpyld(h6, h6);
                q7 = EePcpyld(h7, h7);
                q0 = EeLoadLowLong(q0, src);
                q1 = EeLoadLowLong(q1, src + 16);
                q2 = EeLoadLowLong(q2, src + 32);
                q3 = EeLoadLowLong(q3, src + 48);
                q4 = EeLoadLowLong(q4, src + 64);
                q5 = EeLoadLowLong(q5, src + 80);
                q6 = EeLoadLowLong(q6, src + 96);
                q7 = EeLoadLowLong(q7, src + 112);
                EeStoreQuad(dst, q0);
                EeStoreQuad((u128 *)dst + 1, q1);
                EeStoreQuad((u128 *)dst + 2, q2);
                EeStoreQuad((u128 *)dst + 3, q3);
                EeStoreQuad((u128 *)dst + 4, q4);
                EeStoreQuad((u128 *)dst + 5, q5);
                EeStoreQuad((u128 *)dst + 6, q6);
                EeStoreQuad((u128 *)dst + 7, q7);
                src += 128;
                dst += 128;
            } while ((unsigned int)src != end);
        }
        end = (unsigned int)src + (count & ~63u);
        count &= 63;
        while ((unsigned int)src != end) {
            unsigned long h0, h1, h2, h3;
            u128 q0, q1, q2, q3;

            h0 = EeLoadLong(src + 8);
            h1 = EeLoadLong(src + 24);
            h2 = EeLoadLong(src + 40);
            h3 = EeLoadLong(src + 56);
            q0 = EePcpyld(h0, h0);
            q1 = EePcpyld(h1, h1);
            q2 = EePcpyld(h2, h2);
            q3 = EePcpyld(h3, h3);
            q0 = EeLoadLowLong(q0, src);
            q1 = EeLoadLowLong(q1, src + 16);
            q2 = EeLoadLowLong(q2, src + 32);
            q3 = EeLoadLowLong(q3, src + 48);
            EeStoreQuad(dst, q0);
            EeStoreQuad((u128 *)dst + 1, q1);
            EeStoreQuad((u128 *)dst + 2, q2);
            EeStoreQuad((u128 *)dst + 3, q3);
            src += 64;
            dst += 64;
        }
        if (count & 32) {
            unsigned long h0, h1;
            u128 q0, q1;

            h0 = EeLoadLong(src + 8);
            h1 = EeLoadLong(src + 24);
            q0 = EePcpyld(h0, h0);
            q1 = EePcpyld(h1, h1);
            q0 = EeLoadLowLong(q0, src);
            q1 = EeLoadLowLong(q1, src + 16);
            EeStoreQuad(dst, q0);
            EeStoreQuad((u128 *)dst + 1, q1);
            count -= 32;
            dst += 32;
            src += 32;
        }
        if (count & 16) {
            unsigned long h0;
            u128 q0;

            count -= 16;
            h0 = EeLoadLong(src + 8);
            q0 = EePcpyld(h0, h0);
            q0 = EeLoadLowLong(q0, src);
            *(u128 *)dst = q0;
            src += 16;
            dst += 16;
        }
    }
    if (count < 8)
        goto below_8;
    if (count == 8)
        goto copy_8;
    if (count < 13)
        goto below_13;
    if (count >= 15)
        goto copy_15;
    if (count == 14)
        goto copy_14;
    goto copy_13;
below_13:
    if (count < 11)
        goto below_11;
    if (count >= 12)
        goto copy_12;
    goto copy_11;
below_11:
    if (count == 10)
        goto copy_10;
    goto copy_9;
below_8:
    if (count == 0)
        return;
    if (count < 5)
        goto below_5;
    if (count >= 7)
        goto copy_7;
    if (count == 6)
        goto copy_6;
    goto copy_5;
below_5:
    if (count < 3)
        goto below_3;
    if (count >= 4)
        goto copy_4;
    goto copy_3;
below_3:
    if (count == 2)
        goto copy_2;
copy_1:
    *(unsigned char *)dst = *(const unsigned char *)src;
    return;
copy_2:
    *(unsigned short *)dst = *(const unsigned short *)src;
    return;
copy_3:
    *(unsigned short *)dst = *(const unsigned short *)src;
    *(unsigned char *)(dst + 2) = *(const unsigned char *)(src + 2);
    return;
copy_4:
    *(unsigned int *)dst = *(const unsigned int *)src;
    return;
copy_5:
    *(unsigned int *)dst = *(const unsigned int *)src;
    *(unsigned char *)(dst + 4) = *(const unsigned char *)(src + 4);
    return;
copy_6:
    *(unsigned int *)dst = *(const unsigned int *)src;
    *(unsigned short *)(dst + 4) = *(const unsigned short *)(src + 4);
    return;
copy_7:
    *(unsigned int *)dst = *(const unsigned int *)src;
    *(unsigned short *)(dst + 4) = *(const unsigned short *)(src + 4);
    *(unsigned char *)(dst + 6) = *(const unsigned char *)(src + 6);
    return;
copy_8:
    *(unsigned long *)dst = *(const unsigned long *)src;
    return;
copy_9:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned char *)(dst + 8) = *(const unsigned char *)(src + 8);
    return;
copy_10:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned short *)(dst + 8) = *(const unsigned short *)(src + 8);
    return;
copy_11:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned short *)(dst + 8) = *(const unsigned short *)(src + 8);
    *(unsigned char *)(dst + 10) = *(const unsigned char *)(src + 10);
    return;
copy_12:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned int *)(dst + 8) = *(const unsigned int *)(src + 8);
    return;
copy_13:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned int *)(dst + 8) = *(const unsigned int *)(src + 8);
    *(unsigned char *)(dst + 12) = *(const unsigned char *)(src + 12);
    return;
copy_14:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned int *)(dst + 8) = *(const unsigned int *)(src + 8);
    *(unsigned short *)(dst + 12) = *(const unsigned short *)(src + 12);
    return;
copy_15:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned int *)(dst + 8) = *(const unsigned int *)(src + 8);
    *(unsigned short *)(dst + 12) = *(const unsigned short *)(src + 12);
    *(unsigned char *)(dst + 14) = *(const unsigned char *)(src + 14);
    return;
unaligned:
    if ((unsigned int)dst & 8) {
        *(unsigned long *)dst = LoadLong(src, 0);
        count -= 8;
        src += 8;
        dst += 8;
    }
source_1:
    if (count >= 0x800) {
        end = (unsigned int)src + (count & ~127u);
        count &= 127;
        EeNopPair();
        do {
            unsigned long l0, h0, l1, h1, l2, h2, l3, h3, l4, h4, l5, h5, l6, h6, l7, h7;
            u128 q0, q1, q2, q3, q4, q5, q6, q7;

            EePrefetch(src + 0xC0);
            l0 = LoadLong(src, 0);
            h0 = LoadLong(src, 8);
            l1 = LoadLong(src, 16);
            h1 = LoadLong(src, 24);
            l2 = LoadLong(src, 32);
            h2 = LoadLong(src, 40);
            l3 = LoadLong(src, 48);
            h3 = LoadLong(src, 56);
            l4 = LoadLong(src, 64);
            h4 = LoadLong(src, 72);
            l5 = LoadLong(src, 80);
            h5 = LoadLong(src, 88);
            l6 = LoadLong(src, 96);
            h6 = LoadLong(src, 104);
            l7 = LoadLong(src, 112);
            h7 = LoadLong(src, 120);
            q0 = EePcpyld(h0, l0);
            q1 = EePcpyld(h1, l1);
            q2 = EePcpyld(h2, l2);
            q3 = EePcpyld(h3, l3);
            q4 = EePcpyld(h4, l4);
            q5 = EePcpyld(h5, l5);
            q6 = EePcpyld(h6, l6);
            q7 = EePcpyld(h7, l7);
            EeStoreQuad(dst, q0);
            EeStoreQuad((u128 *)dst + 1, q1);
            EeStoreQuad((u128 *)dst + 2, q2);
            EeStoreQuad((u128 *)dst + 3, q3);
            EeStoreQuad((u128 *)dst + 4, q4);
            EeStoreQuad((u128 *)dst + 5, q5);
            EeStoreQuad((u128 *)dst + 6, q6);
            EeStoreQuad((u128 *)dst + 7, q7);
            src += 128;
            dst += 128;
        } while ((unsigned int)src != end);
    }
    end = (unsigned int)src + (count & ~63u);
    count &= 63;
    while ((unsigned int)src != end) {
        unsigned long l0, h0, l1, h1, l2, h2, l3, h3;
        u128 q0, q1, q2, q3;

        l0 = LoadLong(src, 0);
        h0 = LoadLong(src, 8);
        l1 = LoadLong(src, 16);
        h1 = LoadLong(src, 24);
        l2 = LoadLong(src, 32);
        h2 = LoadLong(src, 40);
        l3 = LoadLong(src, 48);
        h3 = LoadLong(src, 56);
        q0 = EePcpyld(h0, l0);
        q1 = EePcpyld(h1, l1);
        q2 = EePcpyld(h2, l2);
        q3 = EePcpyld(h3, l3);
        EeStoreQuad(dst, q0);
        EeStoreQuad((u128 *)dst + 1, q1);
        EeStoreQuad((u128 *)dst + 2, q2);
        EeStoreQuad((u128 *)dst + 3, q3);
        src += 64;
        dst += 64;
    }
    if (count & 32) {
        unsigned long l0, h0, l1, h1;
        u128 q0, q1;

        l0 = LoadLong(src, 0);
        h0 = LoadLong(src, 8);
        l1 = LoadLong(src, 16);
        h1 = LoadLong(src, 24);
        q0 = EePcpyld(h0, l0);
        q1 = EePcpyld(h1, l1);
        EeStoreQuad(dst, q0);
        EeStoreQuad((u128 *)dst + 1, q1);
        count -= 32;
        dst += 32;
        src += 32;
    }
    if (count & 16) {
        unsigned long l0, h0;
        u128 q0;

        count -= 16;
        l0 = LoadLong(src, 0);
        h0 = LoadLong(src, 8);
        q0 = EePcpyld(h0, l0);
        EeStoreQuad(dst, q0);
        src += 16;
        dst += 16;
    }
    if (count & 8) {
        *(unsigned long *)dst = LoadLong(src, 0);
        count -= 8;
        src += 8;
        dst += 8;
    }
    if (count & 4) {
        *(unsigned int *)dst = LoadWord(src);
        count -= 4;
        src += 4;
        dst += 4;
    }
last_bytes:
    if (count == 0)
        return;
    if (count == 1)
        goto copy_1;
    if (count != 2) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        return;
    }
    dst[0] = src[0];
    dst[1] = src[1];
}
