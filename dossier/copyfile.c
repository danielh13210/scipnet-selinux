#include<sys/sendfile.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<errno.h>
#include<unistd.h>

int copy_file_sendfile(const char *src, const char *dst) {
    int in_fd = open(src, O_RDONLY);
    if (in_fd < 0) return -1;

    struct stat st;
    if (fstat(in_fd, &st) < 0) {
        int saved = errno;
        close(in_fd);
        errno = saved;
        return -1;
    }

    int out_fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC, st.st_mode & 07777);
    if (out_fd < 0) {
        int saved = errno;
        close(in_fd);
        errno = saved;
        return -1;
    }

    off_t offset = 0;
    for (;;) {
        ssize_t n = sendfile(out_fd, in_fd, &offset, 0x7ffff000);
        if (n == 0) break;
        if (n < 0) {
            if (errno == EINTR) continue;
            int saved = errno;
            close(in_fd);
            close(out_fd);
            errno = saved;
            return -1;
        }
    }

    if (close(in_fd) < 0) {
        close(out_fd);
        return -1;
    }
    if (close(out_fd) < 0) return -1;
    return 0;
}

int output_file(const char *src, int out_fd) {
    int in_fd = open(src, O_RDONLY);
    if (in_fd < 0) return -1;

    struct stat st;
    if (fstat(in_fd, &st) < 0) {
        int saved = errno;
        close(in_fd);
        errno = saved;
        return -1;
    }

    off_t offset = 0;
    for (;;) {
        ssize_t n = sendfile(out_fd, in_fd, &offset, 0x7ffff000);
        if (n == 0) break;
        if (n < 0) {
            if (errno == EINTR) continue;
            int saved = errno;
            close(in_fd);
            errno = saved;
            return -1;
        }
    }

    if (close(in_fd) < 0) {
        return -1;
    }
    return 0;
}

