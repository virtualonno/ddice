#include <sys/types.h>
#include <libapi.h>
#include <stdio.h>
#include <sys/file.h>
#include "dd/card.h"

/* Memory-card software/hardware events and file operations. */

int card_timeout = 0;
int card_result = CARD_STATUS_PENDING;
int card_status = CARD_STATUS_PENDING;
int card_step = CARD_STEP_INFO;
int card_loaded = 0;
int card_fd = 0;
unsigned long card_ev0, card_ev1, card_ev2, card_ev3;
unsigned long card_ev10, card_ev11, card_ev12, card_ev13;
struct DIRENTRY card_directory[15];

void card_init(long mode)
{
    InitCARD(mode);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
    EnterCriticalSection();
    card_ev0 = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, 0);
    card_ev1 = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, 0);
    card_ev2 = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, 0);
    card_ev3 = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, 0);
    card_ev10 = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, 0);
    card_ev11 = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, 0);
    card_ev12 = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, 0);
    card_ev13 = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, 0);
    ExitCriticalSection();
    EnableEvent(card_ev0);
    EnableEvent(card_ev1);
    EnableEvent(card_ev2);
    EnableEvent(card_ev3);
    EnableEvent(card_ev10);
    EnableEvent(card_ev11);
    EnableEvent(card_ev12);
    EnableEvent(card_ev13);
}

void card_close_events(void)
{
    EnterCriticalSection();
    CloseEvent(card_ev0);
    CloseEvent(card_ev1);
    CloseEvent(card_ev2);
    CloseEvent(card_ev3);
    CloseEvent(card_ev10);
    CloseEvent(card_ev11);
    CloseEvent(card_ev12);
    CloseEvent(card_ev13);
    ExitCriticalSection();
}

/* Poll all software events; the last signaled event wins. After 120 polls, report an error regardless of the event flags. */
int card_poll_software_events_timed(void)
{
    int event = CARD_EVENT_PENDING;
    if (TestEvent(card_ev0) == 1) event = CARD_EVENT_COMPLETE;
    if (TestEvent(card_ev1) == 1) event = CARD_EVENT_ERROR;
    if (TestEvent(card_ev2) == 1) event = CARD_EVENT_TIMEOUT;
    if (TestEvent(card_ev3) == 1) event = CARD_EVENT_NEW_CARD;
    if (card_timeout++ >= 120) event = CARD_EVENT_ERROR;
    return event;
}

/* Return the first pending software event: 1 for completion, 2 for error, 3 for timeout, 4 for a new card, or 0 if none is pending. */
int card_poll_software_event(void)
{
    if (TestEvent(card_ev0) == 1) return 1;
    if (TestEvent(card_ev1) == 1) return 2;
    if (TestEvent(card_ev2) == 1) return 3;
    if (TestEvent(card_ev3) == 1) return 4;
    return 0;
}

void card_clear_software_events(void)
{
    TestEvent(card_ev0);
    TestEvent(card_ev1);
    TestEvent(card_ev2);
    TestEvent(card_ev3);
}

/* Wait for a hardware event and return 1 for completion, 2 for error, 3 for timeout, or 4 for a new card. */
int card_wait_hardware_event(void)
{
    while (1) {
        if (TestEvent(card_ev10) == 1) return 1;
        if (TestEvent(card_ev11) == 1) return 2;
        if (TestEvent(card_ev12) == 1) return 3;
        if (TestEvent(card_ev13) == 1) return 4;
    }
}

void card_clear_hardware_events(void)
{
    TestEvent(card_ev10);
    TestEvent(card_ev11);
    TestEvent(card_ev12);
    TestEvent(card_ev13);
}

int card_scan_directory(int port, int slot)
{
    char name[32];
    struct DIRENTRY *entry;
    int count = 0;
    sprintf(name, "bu%1d%1d:*", port, slot);
    entry = card_directory;
    if (firstfile(name, entry) == entry) {
        do {
            count++;
            entry++;
        } while (nextfile(entry) == entry);
    }
    return count;
}

int card_count_free_blocks(int count)
{
    int size = 0, i = 0;
    struct DIRENTRY *entry = card_directory;
    for (i = 0, size = 0, entry = card_directory; i < count; i++)
        size += entry[i].size;
    size /= 8192;
    return 15 - size;
}

/* Match up to 21 characters of the requested name. A terminating null in the request accepts a matching prefix. */
int card_directory_has_name_prefix(int count, char *name)
{
    int found = 0;
    int i = 0, j, mismatch;
    struct DIRENTRY *entry = card_directory;
    for (i = 0, found = 0, entry = card_directory; i < count; i++) {
        mismatch = 0;
        for (j = 0; j < 21; j++) {
            if (name[j] == 0) break;
            if (name[j] != entry[i].name[j]) {
                mismatch++;
                break;
            }
        }
        if (mismatch == 0) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Start a nonblocking read of 3584 bytes per requested block. Return -1 if opening fails; otherwise retain the descriptor and poll software events for completion. */
int card_begin_file_read(int port, int slot, char *file, unsigned char *buffer, int blocks)
{
    char name[32];
    int fd, size;
    int result = 0;
    sprintf(name, "bu%1d%1d:%s", port, slot, file);
    size = blocks * 3584;
    fd = open(name, O_RDONLY | O_NOWAIT);
    if (fd != -1) {
        card_fd = fd;
        card_clear_software_events();
        read(fd, buffer, size);
    } else result = -1;
    return result;
}

/* Optionally create the file, then start a nonblocking write of 8192 bytes per block. Return -1 on open failure or 0 after issuing the write. */
int card_begin_file_write(int port, int slot, char *file, unsigned char *buffer, int blocks, int create)
{
    char name[32];
    int fd, size;
    sprintf(name, "bu%1d%1d:%s", port, slot, file);
    if (create == 1) {
        fd = open(name, O_CREAT | (blocks << 16));
        if (fd == -1) return -1;
        close(fd);
    }
    size = blocks * 8192;
    fd = open(name, O_WRONLY | O_NOWAIT);
    if (fd == -1) return -1;
    card_fd = fd;
    card_clear_software_events();
    write(fd, buffer, size);
    return 0;
}

/* Steps 0-4 request card information, await information, request a load, await the load, and publish status. Software events 1-4 mean completion, error, timeout, and new card respectively. */
int card_poll_status(int port, int slot)
{
    int event;
    int channel = (port << 4) + slot;
    switch (card_step) {
    case CARD_STEP_INFO:
        _card_info(channel);
        card_step = CARD_STEP_WAIT_INFO;
        card_timeout = 0;
        card_result = CARD_STATUS_PENDING;
        break;
    case CARD_STEP_WAIT_INFO:
        event = card_poll_software_events_timed();
        if (event != CARD_EVENT_PENDING) {
            switch (event) {
            case CARD_EVENT_COMPLETE:
                card_status = CARD_STATUS_READY;
                if (card_loaded == 1) card_step = CARD_STEP_PUBLISH;
                else card_step = CARD_STEP_LOAD;
                break;
            case CARD_EVENT_TIMEOUT:
                card_status = CARD_STATUS_ABSENT;
                card_step = CARD_STEP_PUBLISH;
                card_loaded = 0;
                break;
            case CARD_EVENT_NEW_CARD:
                card_status = CARD_STATUS_CHANGED;
                card_clear_hardware_events();
                _card_clear(channel);
                card_wait_hardware_event();
                card_step = CARD_STEP_LOAD;
                card_loaded = 0;
                break;
            case CARD_EVENT_ERROR:
            default:
                card_status = CARD_STATUS_ERROR;
                card_step = CARD_STEP_PUBLISH;
                card_loaded = 0;
                break;
            }
        }
        break;
    case CARD_STEP_LOAD:
        card_clear_software_events();
        _card_load(channel);
        card_step = CARD_STEP_WAIT_LOAD;
        card_timeout = 0;
        break;
    case CARD_STEP_WAIT_LOAD:
        event = card_poll_software_events_timed();
        if (event != CARD_EVENT_PENDING) {
            card_step = CARD_STEP_PUBLISH;
            switch (event) {
            case CARD_EVENT_COMPLETE:
                card_loaded = 1;
                break;
            case CARD_EVENT_TIMEOUT:
                card_status = CARD_STATUS_ABSENT;
                card_loaded = 0;
                break;
            case CARD_EVENT_NEW_CARD:
                card_status = CARD_STATUS_UNFORMATTED;
                card_loaded = 0;
                break;
            case CARD_EVENT_ERROR:
            default:
                card_status = CARD_STATUS_ERROR;
                card_loaded = 0;
                break;
            }
        }
        break;
    case CARD_STEP_PUBLISH:
        card_step = CARD_STEP_INFO;
        card_result = card_status;
        break;
    }
    return card_result;
}

/* Wait for formatting to finish and return 1 for completion, -1 for hardware timeout, or -3 for other failures. */
int card_format(int port, int slot)
{
    char name[8];
    int event;
    sprintf(name, "bu%1d%1d:", port, slot);
    card_clear_hardware_events();
    format(name);
    event = card_wait_hardware_event();
    switch (event) {
    case CARD_EVENT_COMPLETE: break;
    case CARD_EVENT_TIMEOUT: event = CARD_STATUS_ABSENT; break;
    default: event = CARD_STATUS_ERROR; break;
    }
    return event;
}

void card_noop(void) {}
int card_get_status(void) { return card_status; }
int card_get_poll_step(void) { return card_step; }
void reset_card_status(void)
{
    card_clear_software_events();
    card_status = CARD_STATUS_PENDING;
    card_loaded = 0;
}
