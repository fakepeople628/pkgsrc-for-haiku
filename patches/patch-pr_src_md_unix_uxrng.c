$NetBSD$

Add Haiku support for random number generation.

--- nspr/pr/src/md/unix/uxrng.c.orig
+++ nspr/pr/src/md/unix/uxrng.c
@@ -37,3 +37,3 @@
-#elif (defined(LINUX) || defined(FREEBSD) || defined(__FreeBSD_kernel__) || \
-       defined(NETBSD) || defined(__NetBSD_kernel__) || defined(OPENBSD) || \
-       defined(__GNU__))
+#elif (defined(LINUX) || defined(FREEBSD) || defined(__FreeBSD_kernel__) || \
+       defined(NETBSD) || defined(__NetBSD_kernel__) || defined(OPENBSD) || \
+       defined(__GNU__) || defined(__HAIKU__))
