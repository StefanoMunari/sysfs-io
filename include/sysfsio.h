#ifndef SYSFS_IO_H
#define SYSFS_IO_H

#include <stdint.h>
#include <stddef.h>

// ERROR CODES
#define SYSFS_OK            0
#define SYSFS_PATH_INVALID -1
#define SYSFS_READ_FAILED  -2
#define SYSFS_WRITE_FAILED -3
#define SYSFS_NOT_FOUND    -4

// SIGNED INTEGERS
int sysfs_read_i8(const char *dir_prefix, int id, const char *key, int8_t *value);
int sysfs_write_i8(const char *dir_prefix, int id, const char *key, int8_t value);

int sysfs_read_i16(const char *dir_prefix, int id, const char *key, int16_t *value);
int sysfs_write_i16(const char *dir_prefix, int id, const char *key, int16_t value);

int sysfs_read_i32(const char *dir_prefix, int id, const char *key, int32_t *value);
int sysfs_write_i32(const char *dir_prefix, int id, const char *key, int32_t value);

int sysfs_read_i64(const char *dir_prefix, int id, const char *key, int64_t *value);
int sysfs_write_i64(const char *dir_prefix, int id, const char *key, int64_t value);

// UNSIGNED INTEGERS
int sysfs_read_u8(const char *dir_prefix, int id, const char *key, uint8_t *value);
int sysfs_write_u8(const char *dir_prefix, int id, const char *key, uint8_t value);

int sysfs_read_u16(const char *dir_prefix, int id, const char *key, uint16_t *value);
int sysfs_write_u16(const char *dir_prefix, int id, const char *key, uint16_t value);

int sysfs_read_u32(const char *dir_prefix, int id, const char *key, uint32_t *value);
int sysfs_write_u32(const char *dir_prefix, int id, const char *key, uint32_t value);

int sysfs_read_u64(const char *dir_prefix, int id, const char *key, uint64_t *value);
int sysfs_write_u64(const char *dir_prefix, int id, const char *key, uint64_t value);

// STANDARD TYPES
int sysfs_read_long(const char *dir_prefix, int id, const char *key, long *value);
int sysfs_write_long(const char *dir_prefix, int id, const char *key, long value);

int sysfs_read_ulong(const char *dir_prefix, int id, const char *key, unsigned long *value);
int sysfs_write_ulong(const char *dir_prefix, int id, const char *key, unsigned long value);

int sysfs_read_int(const char *dir_prefix, int id, const char *key, int *value);
int sysfs_write_int(const char *dir_prefix, int id, const char *key, int value);

int sysfs_read_uint(const char *dir_prefix, int id, const char *key, unsigned int *value);
int sysfs_write_uint(const char *dir_prefix, int id, const char *key, unsigned int value);

// HEX VARIANTS
int sysfs_read_u8_hex(const char *dir_prefix, int id, const char *key, uint8_t *value);
int sysfs_write_u8_hex(const char *dir_prefix, int id, const char *key, uint8_t value);

int sysfs_read_u16_hex(const char *dir_prefix, int id, const char *key, uint16_t *value);
int sysfs_write_u16_hex(const char *dir_prefix, int id, const char *key, uint16_t value);

int sysfs_read_u32_hex(const char *dir_prefix, int id, const char *key, uint32_t *value);
int sysfs_write_u32_hex(const char *dir_prefix, int id, const char *key, uint32_t value);

int sysfs_read_u64_hex(const char *dir_prefix, int id, const char *key, uint64_t *value);
int sysfs_write_u64_hex(const char *dir_prefix, int id, const char *key, uint64_t value);

// STRING AND UTILITY FUNCTIONS
int sysfs_read_string(const char *dir_prefix, int id, const char *key,
                      char *buffer, size_t buffer_size);

int sysfs_find_device(const char *class_path, const char *prefix, int *id_out);

int sysfs_attribute_exists(const char *dir_prefix, int id, const char *key);

#endif /* SYSFS_IO_H */