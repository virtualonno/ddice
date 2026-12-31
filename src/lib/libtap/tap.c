/* PlayStation Multi-Tap controller port polling and interrupt driver. */
#include <sys/types.h>
#include <stdio.h>
#include <strings.h>
#include <libapi.h>
#include "psyq/api_int.h"
#include "psyq/etc_int.h"
#include "psyq/psx_hw.h"

struct TapSioPort {
    volatile unsigned char data;
    unsigned char reserved_data[3];
    volatile unsigned short stat;
    unsigned short reserved_stat;
    volatile unsigned short mode;
    volatile unsigned short ctrl;
    unsigned short reserved_ctrl;
    volatile unsigned short baud;
};

/* "Ps", library id, and PsyQ 4.1 build stamp */
static long __ps_libinfo__[2] = {0x19147350, 0x0041dbb3};
static char *version = "PS-X Control TAP Driver  Ver 3.0";
static struct TapSioPort *sio = (struct TapSioPort *)SIO0_REG_BASE;
static volatile unsigned long *intr = (volatile unsigned long *)INTR_STAT_ADDR;

static long _unused_head[4];
static long port_sel_save;
static struct IntrChainEntry intr_node;
static long tap_enabled;
static long _unused_mid;
static long reset_flag;
static long pad_dr_flag;
static char *rx_buf[2];
static char *tx_buf[2];
static long rx_len[2];
static long tx_len[2];
static long vbl_clear;
static char _unused_tail[32];

static void wait_loop(volatile long n);
static long _SendTAP(char *bufA, long lenA, char *bufB, long lenB);
static void _EnableTAP(void);
static void _DisableTAP(void);

static long set_vbl_clear(long val)
{
    long old = vbl_clear;
    vbl_clear = val;
    return old;
}

static void reset_sio(void)
{
    struct TapSioPort *p = sio;

    p->ctrl = 0x40;
    p->baud = 0x88;
    p->mode = 0x0d;
    p->ctrl = 0;
    wait_loop(10);
    p->ctrl = 0x0002;
    wait_loop(10);
    p->ctrl = 0x2002;
    wait_loop(10);
    p->ctrl = 0;
    reset_flag = 0;
}

static void wait_loop(volatile long n)
{
    while (n--)
        ;
}

#define WAIT_ACK() \
    while (!(*intr & 0x80)) { \
        if (cnt++ > 80) \
            goto err; \
    } \
    cnt = 0; \
    while ((sio->stat & 0x80) == 0x80) { \
        if (cnt++ > 15) \
            goto err; \
    }

#define XFER_MTAP(dly) \
    WAIT_ACK() \
    sio->data = *src++ & tx_mask; \
    wait_loop(dly); \
    sio->ctrl |= 0x10; \
    *intr = ~0x80; \
    cnt = 0; \
    while (!(sio->stat & 0x02)) \
        ; \
    val = sio->data; \
    *dst++ = val;

/* Poll one controller port (direct pad or 4-slot multitap) over SIO0. */
static long poll_port(long port)
{
    char len;
    char dev_type;
    char val;
    char tap_cnt;
    char *dst;
    char *src;
    long sel;
    long tx_mask;
    long delay;
    volatile long cnt;

    cnt = 0;
    sio->baud = 0x88;
    *rx_buf[port] = 0xff;
    tx_mask = 0;
    if (port == 0)
        sel = 0;
    else
        sel = 0x2000;
    sio->ctrl = sel | 2;
    src = tx_buf[port];
    dst = rx_buf[port] + 1;
    if (*src != 0 && src != 0)
        tx_mask = -1;
    src++;
    (void)sio->data;
    wait_loop(40);
    sio->ctrl = sel | 0x1003;
    port_sel_save = sel;
    while (!(sio->stat & 0x01))
        ;
    sio->data = 1;
    wait_loop(20);
    sio->ctrl |= 0x10;
    *intr = ~0x80;
    cnt = 0;
    while (!(sio->stat & 0x02))
        ;
    (void)sio->data;
    wait_loop(40);
    WAIT_ACK()
    sio->data = 0x42;
    wait_loop(25);
    sio->ctrl |= 0x10;
    *intr = ~0x80;
    cnt = 0;
    while (!(sio->stat & 0x02))
        ;
    val = sio->data;
    *dst++ = val;
    dev_type = val & 0xf0;
    len = val & 0x0f;
    if (len == 0)
        len = 16;
    if ((dev_type & 0x80) == 0x80)
        sio->baud = 0x22;
    WAIT_ACK()
    sio->data = 1;
    if ((dev_type & 0x80) != 0x80)
        wait_loop(20);
    sio->ctrl |= 0x10;
    *intr = ~0x80;
    cnt = 0;
    while (!(sio->stat & 0x02))
        ;
    val = sio->data;
    if (val != 0x5a)
        goto err;
    if ((dev_type & 0x80) != 0x80) {
        while (len > 0) {
            WAIT_ACK()
            sio->data = *src++ & tx_mask;
            wait_loop(10);
            sio->ctrl |= 0x10;
            *intr = ~0x80;
            cnt = 0;
            while (!(sio->stat & 0x02)) {
                if (*intr & 0x80) {
                    while (!(sio->stat & 0x02))
                        ;
                    (void)sio->data;
                    goto err;
                }
            }
            val = sio->data;
            *dst++ = val;
            WAIT_ACK()
            sio->data = *src++ & tx_mask;
            wait_loop(10);
            sio->ctrl |= 0x10;
            *intr = ~0x80;
            cnt = 0;
            while (!(sio->stat & 0x02))
                ;
            val = sio->data;
            *dst++ = val;
            len--;
        }
    } else {
        sio->baud = 0x88;
        tap_cnt = 4;
        delay = 10;
        do {
            WAIT_ACK()
            sio->data = 0x42;
            wait_loop(delay);
            sio->ctrl |= 0x10;
            *intr = ~0x80;
            cnt = 0;
            *dst++ = 0;
            while (!(sio->stat & 0x02))
                ;
            val = sio->data;
            *dst++ = val;
            WAIT_ACK()
            sio->data = 0;
            wait_loop(delay);
            sio->ctrl |= 0x10;
            *intr = ~0x80;
            cnt = 0;
            while (!(sio->stat & 0x02))
                ;
            val = sio->data;
            if (val != 0x5a)
                dst[-2] = 0xff;
            XFER_MTAP(delay)
            XFER_MTAP(delay)
            XFER_MTAP(delay)
            XFER_MTAP(delay)
            XFER_MTAP(delay)
            XFER_MTAP(delay)
            if (tap_cnt == 4) {
                sio->baud = 0x22;
                delay = 0;
            }
            tap_cnt--;
        } while (tap_cnt > 0);
    }
    *rx_buf[port] = 0;
    sio->baud = 0x88;
    sio->ctrl = 0;
    return 0;

err:
    *rx_buf[port] = 0xff;
    wait_loop(10);
    sio->baud = 0x88;
    sio->ctrl = 0;
    return 0xffff;
}

static long vbl_handler(void)
{
    sio->ctrl = 0;
    wait_loop(10);
    if (tap_enabled) {
        poll_port(0);
        poll_port(1);
        if (pad_dr_flag)
            PAD_dr();
    }
    if (vbl_clear)
        *intr = ~1;
    return 0;
}

static long vbl_check(void)
{
    volatile unsigned long *p = intr;

    if (!(p[1] & 1) || !(p[0] & 1))
        return 0;
    return 1;
}

static void init_intr_node(void)
{
    intr_node.handler = vbl_handler;
    intr_node.check = vbl_check;
    intr_node.next = 0;
    intr_node.unused = 0;
}

static long _InitTAP(char *bufA, long lenA, char *bufB, long lenB)
{
    printf("%s\n", version);
    pad_dr_flag = 0;
    _DisableTAP();
    _SendTAP(0, 0, 0, 0);
    rx_buf[0] = bufA;
    rx_buf[1] = bufB;
    rx_len[0] = lenA;
    rx_len[1] = lenB;
    bzero(bufA, lenA);
    bzero(bufB, lenB);
    init_intr_node();
    _EnableTAP();
    return 1;
}

static long _SendTAP(char *bufA, long lenA, char *bufB, long lenB)
{
    tx_buf[0] = bufA;
    tx_buf[1] = bufB;
    tx_len[0] = lenA;
    tx_len[1] = lenB;
    return 1;
}

static long _StartTAP(void)
{
    volatile unsigned long *p;

    reset_sio();
    EnterCriticalSection();
    SysDeqIntRP(1, &intr_node);
    SysEnqIntRP(1, &intr_node);
    p = intr;
    p[0] = ~1;
    p[1] |= 1;
    set_vbl_clear(0);
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    return 1;
}

static void _StopTAP(void)
{
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(1, &intr_node);
    ExitCriticalSection();
}

static void _EnableTAP(void)
{
    tap_enabled = 1;
}

static void _DisableTAP(void)
{
    tap_enabled = 0;
}

long InitTAP(char *bufA, long lenA, char *bufB, long lenB)
{
    return _InitTAP(bufA, lenA, bufB, lenB);
}

long StartTAP(void)
{
    return _StartTAP();
}

long StopTAP(void)
{
    _StopTAP();
}

long SendTAP(char *bufA, long lenA, char *bufB, long lenB)
{
    return _SendTAP(bufA, lenA, bufB, lenB);
}

void EnableTAP(void)
{
    _EnableTAP();
}

void DisableTAP(void)
{
    _DisableTAP();
}
