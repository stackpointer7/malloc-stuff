#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
int main(void) {
	long *mem01 = malloc(2048), *mem02 = malloc(2048);
	free(mem01);
	const long main_arena = *mem01 - 96;
	free(mem02);
	int maps = open("/proc/self/maps", O_RDONLY);
	char *buf = NULL, c;
	size_t buf_size = 0;
	while (read(maps, &c, 1)) {
		buf = realloc(buf, buf_size + 1);
		buf[buf_size++] = c;
	}
	buf = realloc(buf, buf_size + 1);
	buf[buf_size] = 0;
	char *cpy = buf;
	buf = strstr(buf, "libc");
	while (*(buf--) != '\n');
	buf += 2;
	char new[13];
	memcpy(new, buf, 12);
	new[12] = 0;
	free(cpy);
	close(maps);
	const long libc_base = strtoul(new, NULL, 16);
	printf("main arena offset: 0x%02lx\n", main_arena - libc_base);
}
