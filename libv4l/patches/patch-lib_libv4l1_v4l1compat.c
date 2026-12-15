--- lib/libv4l1/v4l1compat.c.orig	2026-12-15 11:18:21.042205184 +0000
+++ lib/libv4l1/v4l1compat.c	2026-12-15 11:19:16.074711040 +0000
@@ -91,7 +91,11 @@
 }
 
 #ifdef LIBV4L_HAVE_POSIX_IOCTL
+#ifdef __HAIKU__
+LIBV4L_PUBLIC int (ioctl)(int fd, unsigned long request, ...)
+#else
 LIBV4L_PUBLIC int ioctl(int fd, int request, ...)
+#endif
 #else
 LIBV4L_PUBLIC int ioctl(int fd, unsigned long int request, ...)
 #endif
