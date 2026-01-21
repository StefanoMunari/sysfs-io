sysfs-io
========

**sysfs-io** is a small, C userspace library that provides
**type-safe, explicit read/write helpers for Linux sysfs attributes**
exposed by kernel drivers.

Design
------

This library treats sysfs as a **stable, text-based kernel ABI**, accessed via simple file I/O.

It does **not** attempt to model or abstract the kernel device hierarchy.
There are no device, bus, or driver objects, and no implicit enumeration
logic. All paths and semantics remain explicit and under the caller’s
control.

The goal is to make sysfs access:

- Safe (typed APIs)
- Standardized parsing and formatting
- Clear and predictable (no hidden behavior)

Scope
-----

sysfs-io focuses on **attribute access**, not device discovery.

For device enumeration or hotplug handling, use ``libudev``.
For structured configuration, consider ``configfs``.
For fast-path or binary data, prefer ``ioctl`` or ``netlink``.

The library provides:

- Typed read/write helpers for:
  - Signed integers (i8, i16, i32, i64)
  - Unsigned integers (u8, u16, u32, u64)
  - Standard C types (int, long, unsigned long, etc.)
- Hexadecimal variants for register-style attributes
- String attribute reading
- Attribute existence checks
- Simple helpers for locating devices by name prefix
- Consistent error handling

Example
-------

::

   uint32_t mtu;
   sysfs_read_u32("/sys/class/net/eth", 0, "mtu", &mtu);
   sysfs_write_u32("/sys/class/net/eth", 0, "mtu", 1500);
