#include "kernel_monitor.h"

void kernel_monitor_init(void) {
	char c;
	uint32_t size = 0;
	uint32_t capacity = 16;
	char* buf = malloc(capacity * sizeof(char));

	if (buf == NULL) { printf("Failed to allocate\n"); return; }


	do {
		printf("ICS143A>");
		do {
			if (size == capacity) {
				capacity *= 2;
				buf = realloc(buf, capacity * sizeof(char));
				if (buf == NULL) { printf("Failed to allocate\n"); return; }
			}
			c = input_getc();
			printf("%c", c);
			buf[size++] = c;
		} while (c != 10 && c != 13);
		buf[size] = '\0';
		size = 0;

		if (strncmp_m(buf, "whoami", 6) == 0) {
			printf("Min Kang\n");
		} else if (strncmp_m(buf, "exit", 4) == 0) {
			break;
		} else {
			printf("invalid command\n");
		}
	} while(1);
}

bool strncmp_m(char* a, char* b, int16_t n) {
	while (n-- > 0) {
		if (*(a++) != *(b++)) { return *(--a) - *(--b); }
	}
	return 0;
}
