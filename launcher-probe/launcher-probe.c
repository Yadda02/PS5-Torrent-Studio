/* Torrent Studio v0.4 startup probe. No app registration or browser calls. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef PROBE_LOG
#define PROBE_LOG "/data/ps5-torrent-studio/launcher-probe.log"
#endif

int sceKernelSendNotificationRequest(int, const void *, size_t, int);

int main(void) {
    static const char msg[] = "Torrent Studio probe: main() entered successfully.\n";
    puts("Torrent Studio probe: main() entered.");
    int result = 0;
    int fd = open(PROBE_LOG, O_WRONLY | O_CREAT | O_APPEND | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC, 0600);
    if (fd < 0) {
        result = errno;
    } else {
        struct stat st;
        if (fstat(fd, &st) < 0) {
            result = errno;
        } else if (!S_ISREG(st.st_mode) || st.st_nlink != 1) {
            result = EINVAL;
        } else {
            size_t pos = 0;
            while (pos < sizeof(msg) - 1) {
                ssize_t n = write(fd, msg + pos, sizeof(msg) - 1 - pos);
                if (n < 0 && errno == EINTR) continue;
                if (n <= 0) { result = n < 0 ? errno : EIO; break; }
                pos += (size_t)n;
            }
            if (result == 0 && fsync(fd) < 0) result = errno;
        }
        if (close(fd) < 0 && result == 0) result = errno;
    }
    struct { char reserved[45]; char message[3075]; } request = {0};
    if (result == 0) {
        snprintf(request.message, sizeof request.message,
                 "Torrent Studio probe: startup OK. See launcher-probe.log.");
    } else {
        snprintf(request.message, sizeof request.message,
                 "Torrent Studio probe: startup OK, log failed (errno %d).", result);
    }
    puts(request.message);
    sceKernelSendNotificationRequest(0, &request, sizeof request, 0);
    return result != 0;
}
