#include <stdio.h>
#include "sysfsio.h"

int main(void)
{
	uint32_t mtu;
	int ret = sysfs_read_u32("/sys/class/net/eno", 1, "mtu", &mtu);
	if (ret != SYSFS_OK) {
		printf("sysfs_read_u32:err(%d)\n", ret);
		return ret;
	}
	printf("mtu:%u\n", mtu);
	ret = sysfs_write_u32("/sys/class/net/eno", 1, "mtu", mtu);
	if (ret != SYSFS_OK) {
		printf("sysfs_write_u32:err(%d)\n", ret);
		return ret;
	}

	return 0;
}