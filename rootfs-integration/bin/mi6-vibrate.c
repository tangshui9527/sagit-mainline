/* mi6-vibrate: trigger one rumble pulse on the spmi_haptics input device */
#include <errno.h>
#include <fcntl.h>
#include <linux/input.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

static int open_haptics(void)
{
    char path[64], name[64];
    for (int i = 0; i < 16; i++) {
        snprintf(path, sizeof(path), "/dev/input/event%d", i);
        int fd = open(path, O_RDWR);
        if (fd < 0)
            continue;
        memset(name, 0, sizeof(name));
        if (ioctl(fd, EVIOCGNAME(sizeof(name) - 1), name) >= 0 &&
            strcmp(name, "spmi_haptics") == 0)
            return fd;
        close(fd);
    }
    return -1;
}

int main(int argc, char **argv)
{
    int ms = argc > 1 ? atoi(argv[1]) : 100;
    if (ms <= 0 || ms > 2000) ms = 100;
    int fd = open_haptics();
    if (fd < 0) { fprintf(stderr, "no spmi_haptics device\n"); return 1; }
    struct ff_effect e;
    memset(&e, 0, sizeof(e));
    e.type = FF_RUMBLE;
    e.id = -1;
    e.u.rumble.strong_magnitude = 0x5000;
    e.u.rumble.weak_magnitude = 0;
    e.replay.length = ms;
    e.replay.delay = 0;
    if (ioctl(fd, EVIOCSFF, &e) < 0) { perror("EVIOCSFF"); close(fd); return 1; }
    struct input_event ie;
    memset(&ie, 0, sizeof(ie));
    ie.type = EV_FF; ie.code = e.id; ie.value = 1;
    if (write(fd, &ie, sizeof(ie)) != sizeof(ie)) { perror("write play"); }
    usleep(ms * 1000);
    ie.value = 0;
    if (write(fd, &ie, sizeof(ie)) != sizeof(ie)) { perror("write stop"); }
    ioctl(fd, EVIOCRMFF, e.id);
    close(fd);
    return 0;
}
