#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

struct bank {
	const char *name;
	off_t page;
	off_t off;
	int pins;
};

static const struct bank banks[] = {
	{"PB", 0x01c20000, 0x800 + 1 * 0x24 + 0x10, 8},
	{"PC", 0x01c20000, 0x800 + 2 * 0x24 + 0x10, 17},
	{"PD", 0x01c20000, 0x800 + 3 * 0x24 + 0x10, 28},
	{"PE", 0x01c20000, 0x800 + 4 * 0x24 + 0x10, 18},
	{"PF", 0x01c20000, 0x800 + 5 * 0x24 + 0x10, 6},
	{"PG", 0x01c20000, 0x800 + 6 * 0x24 + 0x10, 14},
	{"PH", 0x01c20000, 0x800 + 7 * 0x24 + 0x10, 12},
	{"PL", 0x01f02000, 0xc00 + 0 * 0x24 + 0x10, 12},
};

static uint32_t read_reg(int fd, off_t page, off_t off)
{
	void *map = mmap(NULL, 4096, PROT_READ, MAP_SHARED, fd, page);
	uint32_t val;

	if (map == MAP_FAILED)
		return 0;
	val = *(volatile uint32_t *)((uint8_t *)map + off);
	munmap(map, 4096);
	return val;
}

int main(void)
{
	int fd = open("/dev/mem", O_RDONLY | O_SYNC);
	uint32_t before[8], after[8];
	int i, p, changes = 0;

	if (fd < 0) {
		perror("open /dev/mem");
		return 1;
	}

	for (i = 0; i < 8; i++)
		before[i] = read_reg(fd, banks[i].page, banks[i].off);

	printf("\n========================================\n");
	printf("SNAPSHOT 1 (UNPLUGGED) DONE!\n");
	printf(">>> PLUG IN MICRO-USB OTG ADAPTER NOW! (15s) <<<\n");
	printf("========================================\n");
	fflush(stdout);
	sleep(15);

	for (i = 0; i < 8; i++)
		after[i] = read_reg(fd, banks[i].page, banks[i].off);

	printf("\n=== GPIO CHANGES (UNPLUGGED -> OTG) ===\n");
	for (i = 0; i < 8; i++) {
		uint32_t diff = before[i] ^ after[i];
		for (p = 0; p < banks[i].pins; p++) {
			if (diff & (1u << p)) {
				printf("CHANGED: %s%d: %u -> %u\n",
				       banks[i].name, p,
				       (before[i] >> p) & 1,
				       (after[i] >> p) & 1);
				changes++;
			}
		}
	}
	if (!changes)
		printf("NO GPIO PINS CHANGED!\n");
	printf("RAW PH before=0x%08x after=0x%08x (PH8: %u -> %u)\n",
	       before[6], after[6], (before[6] >> 8) & 1, (after[6] >> 8) & 1);
	fflush(stdout);
	close(fd);
	return 0;
}
