$NetBSD: patch-lib_libv4l-mplane_libv4l-mplane.c,v 1.1 2020/09/02 09:54:33 ryoon Exp $

--- lib/libv4l-mplane/libv4l-mplane.c.orig	2017-01-22 17:33:34.000000000 +0000
+++ lib/libv4l-mplane/libv4l-mplane.c
@@ -23,9 +23,11 @@
 #include <stddef.h>
 #include <string.h>
 #include <unistd.h>
+#if !defined(__HAIKU__)
 #include <sys/syscall.h>
+#endif
 
-#if defined(__OpenBSD__)
+#if defined(__OpenBSD__) || defined(__NetBSD__)
 #include <sys/videoio.h>
 #include <sys/ioctl.h>
 #else
@@ -34,12 +36,25 @@
 
 #include "libv4l-plugin.h"
 
+#if defined(__HAIKU__)
+
+#define SYS_IOCTL(fd, cmd, arg) \
+        ioctl((int)(fd), (unsigned long)(cmd), (void *)(arg))
+#define SYS_READ(fd, buf, len) \
+        read((int)(fd), (void *)(buf), (size_t)(len))
+#define SYS_WRITE(fd, buf, len) \
+        write((int)(fd), (const void *)(buf), (size_t)(len))
+
+#else
+
 #define SYS_IOCTL(fd, cmd, arg) \
-	syscall(SYS_ioctl, (int)(fd), (unsigned long)(cmd), (void *)(arg))
+        syscall(SYS_ioctl, (int)(fd), (unsigned long)(cmd), (void *)(arg))
 #define SYS_READ(fd, buf, len) \
-	syscall(SYS_read, (int)(fd), (void *)(buf), (size_t)(len));
+        syscall(SYS_read, (int)(fd), (void *)(buf), (size_t)(len));
 #define SYS_WRITE(fd, buf, len) \
-	syscall(SYS_write, (int)(fd), (const void *)(buf), (size_t)(len));
+        syscall(SYS_write, (int)(fd), (const void *)(buf), (size_t)(len));
+
+#endif
 
 
 #if HAVE_VISIBILITY
