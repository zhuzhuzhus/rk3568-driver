// devmem.c
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <addr> <width:8|16|32>\n", argv[0]);
        return -1;
    }

    off_t addr = strtoull(argv[1], NULL, 0);
    int width = atoi(argv[2]);
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    off_t page_base = addr & ~(getpagesize() - 1);
    off_t page_offset = addr - page_base;

    void *map_base = mmap(NULL, getpagesize(), PROT_READ | PROT_WRITE, MAP_SHARED, fd, page_base);
    if (map_base == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return -1;
    }

    void *virt_addr = (char *)map_base + page_offset;

    if (width == 8)
        printf("Value: 0x%02x\n", *(volatile uint8_t *)virt_addr);
    else if (width == 16)
        printf("Value: 0x%04x\n", *(volatile uint16_t *)virt_addr);
    else
        printf("Value: 0x%08x\n", *(volatile uint32_t *)virt_addr);

    munmap(map_base, getpagesize());
    close(fd);
    return 0;
}
