$NetBSD: patch-lib_libv4lconvert_libv4lsyscall-priv.h,v 1.2 2022/05/17 11:55:23 jperkin Exp $

Support NetBSD and SunOS.

--- lib/libv4lconvert/libv4lsyscall-priv.h.orig	2017-01-22 17:33:34.000000000 +0000
+++ lib/libv4lconvert/libv4lsyscall-priv.h
@@ -34,6 +34,18 @@
 /* Some of these headers are not needed by us, but by linux/videodev2.h,
    which is broken on some systems and doesn't include them itself :( */
 
+#if defined(__HAIKU__)
+#include <sys/types.h>
+#include <sys/ioccom.h>
+#include <fcntl.h>
+#include <sys/mman.h>
+#include <unistd.h>
+
+#define _IOC_NR(cmd) ((cmd) & 0xFF)
+#define _IOC_TYPE(cmd) IOCGROUP(cmd)
+#define MMAP2_PAGE_SHIFT 0
+#endif
+
 #ifdef linux
 #include <sys/time.h>
 #include <sys/syscall.h>
@@ -59,11 +71,10 @@
 #define	_IOC_NR(cmd) ((cmd) & 0xFF)
 #define	_IOC_TYPE(cmd) IOCGROUP(cmd)
 #define	_IOC_SIZE(cmd) IOCPARM_LEN(cmd)
-#define	MAP_ANONYMOUS MAP_ANON
 #define	MMAP2_PAGE_SHIFT 0
 #endif
 
-#if defined(__OpenBSD__)
+#if defined(__OpenBSD__) || defined(__NetBSD__)
 #include <sys/syscall.h>
 #include <sys/types.h>
 #include <sys/ioctl.h>
@@ -72,6 +83,16 @@
 #define	MMAP2_PAGE_SHIFT 0
 #endif
 
+#if defined(__sun)
+#include <sys/syscall.h>
+#include <sys/types.h>
+#include <sys/ioccom.h>
+#include <sys/ioctl.h>
+#define	_IOC_NR(cmd) ((cmd) & 0x100)
+#define	_IOC_TYPE(cmd) 'V' /* XXX: hack */
+#define	MMAP2_PAGE_SHIFT 0
+#endif
+
 #undef SYS_OPEN
 #undef SYS_CLOSE
 #undef SYS_IOCTL
@@ -82,12 +103,32 @@
 
 #ifndef CONFIG_SYS_WRAPPER
 
+#if defined(__HAIKU__)
+
+#define SYS_OPEN(file, oflag, mode) \
+        open((const char *)(file), (int)(oflag), (mode_t)(mode))
+#define SYS_CLOSE(fd) \
+        close((int)(fd))
+#define SYS_IOCTL(fd, cmd, arg) \
+        ioctl((int)(fd), (unsigned long)(cmd), (void *)(arg))
+#define SYS_READ(fd, buf, len) \
+        read((int)(fd), (void *)(buf), (size_t)(len))
+#define SYS_WRITE(fd, buf, len) \
+        write((int)(fd), (const void *)(buf), (size_t)(len))
+#define SYS_MMAP(addr, len, prot, flags, fd, off) \
+        mmap((void *)(addr), (size_t)(len), (int)(prot), \
+             (int)(flags), (int)(fd), (off_t)(off))
+#define SYS_MUNMAP(addr, len) \
+        munmap((void *)(addr), (size_t)(len))
+
+#else
+
 #ifdef SYS_openat
 #define SYS_OPEN(file, oflag, mode) \
-	syscall(SYS_openat, AT_FDCWD, (const char *)(file), (int)(oflag), (mode_t)(mode))
+        syscall(SYS_openat, AT_FDCWD, (const char *)(file), (int)(oflag), (mode_t)(mode))
 #else
 #define SYS_OPEN(file, oflag, mode) \
-	syscall(SYS_open, (const char *)(file), (int)(oflag), (mode_t)(mode))
+        syscall(SYS_open, (const char *)(file), (int)(oflag), (mode_t)(mode))
 #endif
 #define SYS_CLOSE(fd) \
 	syscall(SYS_close, (int)(fd))
@@ -111,6 +152,14 @@
 #define SYS_MMAP(addr, len, prot, flags, fd, offset) \
 	__syscall((quad_t)SYS_mmap, (void *)(addr), (size_t)(len), \
 			(int)(prot), (int)(flags), (int)(fd), 0, (off_t)(offset))
+#elif defined(__NetBSD__)
+#define SYS_MMAP(addr, len, prot, flags, fd, offset) \
+	__syscall((quad_t)SYS_mmap, (void *)(addr), (size_t)(len), \
+			(int)(prot), (int)(flags), (int)(fd), 0, (off_t)(offset))
+#elif defined(__sun)
+#define SYS_MMAP(addr, len, prot, flags, fd, offset) \
+	syscall(SYS_mmap, (void *)(addr), (size_t)(len), \
+			(int)(prot), (int)(flags), (int)(fd), 0, (off_t)(offset))
 #else
 #define SYS_MMAP(addr, len, prot, flags, fd, off) \
 	syscall(SYS_mmap2, (void *)(addr), (size_t)(len), \
@@ -120,7 +169,9 @@
 #define SYS_MUNMAP(addr, len) \
 	syscall(SYS_munmap, (void *)(addr), (size_t)(len))
 
-#else
+#endif /* __HAIKU__ */
+
+#else /* CONFIG_SYS_WRAPPER */
 
 int v4lx_open_wrapper(const char *, int, int);
 int v4lx_close_wrapper(int);
