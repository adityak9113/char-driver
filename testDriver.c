#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int main()
{
    int fd;
    char write_buf[] = "Hello from user space!";
    char read_buf[1024] = {0};

    /* Step 1: Open the device */
    fd = open("/dev/my_driver", O_RDWR);
    if (fd < 0) {
        printf("Failed to open device\n");
        return -1;
    }
    printf("Device opened\n");

    /* Step 2: Write to driver */
    write(fd, write_buf, strlen(write_buf));
    printf("Written: %s\n", write_buf);

    /* Step 3: Read back from driver */
    read(fd, read_buf, sizeof(read_buf));
    printf("Read back: %s\n", read_buf);

    /* Step 4: Close */
    close(fd);
    printf("Device closed\n");

    return 0;
}