#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <stdint.h>
#include <inttypes.h>

#include "sysfsio.h"

#define SYSFS_MAX_PATH 256
#define SYSFS_MAX_VALUE 1024

// GENERIC INTEGER READ/WRITE MACROS
// generate type-specific sysfs read/write functions

// Macro to build sysfs path
#define SYSFS_BUILD_PATH(path, dir_prefix, id, key)                    \
	do {                                                           \
		int _ret;                                              \
		if (id >= 0)                                           \
			_ret = snprintf(path, sizeof(path), "%s%d/%s", \
					dir_prefix, id, key);          \
		else                                                   \
			_ret = snprintf(path, sizeof(path), "%s/%s",   \
					dir_prefix, key);              \
		if (_ret >= sizeof(path))                              \
			return SYSFS_PATH_INVALID;                     \
	} while (0)

// Macro to define a type-specific sysfs read function
#define DEFINE_SYSFS_READ_INT(type, suffix, fmt_specifier)       \
	int sysfs_read_##suffix(const char *dir_prefix, int id,  \
				const char *key, type *value)    \
	{                                                        \
		char path[SYSFS_MAX_PATH];                       \
		FILE *fp;                                        \
                                                                 \
		if (!dir_prefix || !key || !value)               \
			return SYSFS_PATH_INVALID;               \
                                                                 \
		SYSFS_BUILD_PATH(path, dir_prefix, id, key);     \
                                                                 \
		fp = fopen(path, "r");                           \
		if (!fp)                                         \
			return SYSFS_READ_FAILED;                \
                                                                 \
		if (fscanf(fp, "%" fmt_specifier, value) != 1) { \
			fclose(fp);                              \
			return SYSFS_READ_FAILED;                \
		}                                                \
                                                                 \
		fclose(fp);                                      \
		return SYSFS_OK;                                 \
	}

// Macro to define a type-specific sysfs write function
#define DEFINE_SYSFS_WRITE_INT(type, suffix, fmt_specifier)           \
	int sysfs_write_##suffix(const char *dir_prefix, int id,      \
				 const char *key, type value)         \
	{                                                             \
		char path[SYSFS_MAX_PATH];                            \
		FILE *fp;                                             \
                                                                      \
		if (!dir_prefix || !key)                              \
			return SYSFS_PATH_INVALID;                    \
                                                                      \
		SYSFS_BUILD_PATH(path, dir_prefix, id, key);          \
                                                                      \
		fp = fopen(path, "w");                                \
		if (!fp)                                              \
			return SYSFS_WRITE_FAILED;                    \
                                                                      \
		if (fprintf(fp, "%" fmt_specifier "\n", value) < 0) { \
			fclose(fp);                                   \
			return SYSFS_WRITE_FAILED;                    \
		}                                                     \
                                                                      \
		fclose(fp);                                           \
		return SYSFS_OK;                                      \
	}

// Macro to define both read and write for a type
#define DEFINE_SYSFS_INT_OPS(type, suffix, fmt_specifier)  \
	DEFINE_SYSFS_READ_INT(type, suffix, fmt_specifier) \
	DEFINE_SYSFS_WRITE_INT(type, suffix, fmt_specifier)

// INSTANTIATE FUNCTIONS

// Signed types
DEFINE_SYSFS_INT_OPS(int8_t, i8, SCNd8)
DEFINE_SYSFS_INT_OPS(int16_t, i16, SCNd16)
DEFINE_SYSFS_INT_OPS(int32_t, i32, SCNd32)
DEFINE_SYSFS_INT_OPS(int64_t, i64, SCNd64)

// Unsigned types
DEFINE_SYSFS_INT_OPS(uint8_t, u8, SCNu8)
DEFINE_SYSFS_INT_OPS(uint16_t, u16, SCNu16)
DEFINE_SYSFS_INT_OPS(uint32_t, u32, SCNu32)
DEFINE_SYSFS_INT_OPS(uint64_t, u64, SCNu64)

// Standard types
DEFINE_SYSFS_INT_OPS(long, long, "ld")
DEFINE_SYSFS_INT_OPS(unsigned long, ulong, "lu")
DEFINE_SYSFS_INT_OPS(int, int, "d")
DEFINE_SYSFS_INT_OPS(unsigned int, uint, "u")

// Hex variants (useful for reading/writing hex values)
#define DEFINE_SYSFS_READ_HEX(type, suffix, fmt_specifier)            \
	int sysfs_read_##suffix##_hex(const char *dir_prefix, int id, \
				      const char *key, type *value)   \
	{                                                             \
		char path[SYSFS_MAX_PATH];                            \
		FILE *fp;                                             \
                                                                      \
		if (!dir_prefix || !key || !value)                    \
			return SYSFS_PATH_INVALID;                    \
                                                                      \
		SYSFS_BUILD_PATH(path, dir_prefix, id, key);          \
                                                                      \
		fp = fopen(path, "r");                                \
		if (!fp)                                              \
			return SYSFS_READ_FAILED;                     \
                                                                      \
		if (fscanf(fp, "%" fmt_specifier, value) != 1) {      \
			fclose(fp);                                   \
			return SYSFS_READ_FAILED;                     \
		}                                                     \
                                                                      \
		fclose(fp);                                           \
		return SYSFS_OK;                                      \
	}

#define DEFINE_SYSFS_WRITE_HEX(type, suffix, fmt_specifier)             \
	int sysfs_write_##suffix##_hex(const char *dir_prefix, int id,  \
				       const char *key, type value)     \
	{                                                               \
		char path[SYSFS_MAX_PATH];                              \
		FILE *fp;                                               \
                                                                        \
		if (!dir_prefix || !key)                                \
			return SYSFS_PATH_INVALID;                      \
                                                                        \
		SYSFS_BUILD_PATH(path, dir_prefix, id, key);            \
                                                                        \
		fp = fopen(path, "w");                                  \
		if (!fp)                                                \
			return SYSFS_WRITE_FAILED;                      \
                                                                        \
		if (fprintf(fp, "0x%" fmt_specifier "\n", value) < 0) { \
			fclose(fp);                                     \
			return SYSFS_WRITE_FAILED;                      \
		}                                                       \
                                                                        \
		fclose(fp);                                             \
		return SYSFS_OK;                                        \
	}

#define DEFINE_SYSFS_HEX_OPS(type, suffix, fmt_specifier)  \
	DEFINE_SYSFS_READ_HEX(type, suffix, fmt_specifier) \
	DEFINE_SYSFS_WRITE_HEX(type, suffix, fmt_specifier)

// Hex operations for unsigned types
DEFINE_SYSFS_HEX_OPS(uint8_t, u8, SCNx8)
DEFINE_SYSFS_HEX_OPS(uint16_t, u16, SCNx16)
DEFINE_SYSFS_HEX_OPS(uint32_t, u32, SCNx32)
DEFINE_SYSFS_HEX_OPS(uint64_t, u64, SCNx64)

// STRING AND UTILITY FUNCTIONS

int sysfs_read_string(const char *dir_prefix, int id, const char *key,
		      char *buffer, size_t buffer_size)
{
	char path[SYSFS_MAX_PATH];
	FILE *fp;
	size_t len;

	if (!dir_prefix || !key || !buffer || buffer_size == 0)
		return SYSFS_PATH_INVALID;

	SYSFS_BUILD_PATH(path, dir_prefix, id, key);

	fp = fopen(path, "r");
	if (!fp)
		return SYSFS_READ_FAILED;

	if (!fgets(buffer, buffer_size, fp)) {
		fclose(fp);
		return SYSFS_READ_FAILED;
	}

	fclose(fp);

	// Remove trailing newline if present
	len = strlen(buffer);
	if (len > 0 && buffer[len - 1] == '\n')
		buffer[len - 1] = '\0';

	return SYSFS_OK;
}

int sysfs_find_device(const char *class_path, const char *prefix, int *id_out)
{
	DIR *dir;
	struct dirent *entry;
	int prefix_len;
	int found = 0;

	if (!class_path || !prefix || !id_out)
		return SYSFS_PATH_INVALID;

	dir = opendir(class_path);
	if (!dir)
		return SYSFS_PATH_INVALID;

	prefix_len = strlen(prefix);

	while ((entry = readdir(dir)) != NULL) {
		// Skip . and ..
		if (entry->d_name[0] == '.')
			continue;

		// Check if name starts with prefix
		if (strncmp(entry->d_name, prefix, prefix_len) == 0) {
			// Try to parse ID from rest of name
			char *endptr;
			long id =
				strtol(entry->d_name + prefix_len, &endptr, 10);

			// Valid if entire suffix was a number
			if (*endptr == '\0' &&
			    entry->d_name + prefix_len != endptr) {
				*id_out = (int)id;
				found = 1;
				break;
			}
		}
	}

	closedir(dir);
	return found ? SYSFS_OK : SYSFS_NOT_FOUND;
}

int sysfs_attribute_exists(const char *dir_prefix, int id, const char *key)
{
	char path[SYSFS_MAX_PATH];
	FILE *fp;

	if (!dir_prefix || !key)
		return 0;

	SYSFS_BUILD_PATH(path, dir_prefix, id, key);

	fp = fopen(path, "r");
	if (!fp)
		return 0;

	fclose(fp);
	return 1;
}