$NetBSD$

Fix MAXPATHLEN when PATH_MAX is not defined on Haiku.

--- libiberty/getpwd.c.orig	2026-12-12 06:56:56.002621440 +0000
+++ libiberty/getpwd.c	2026-12-12 06:59:05.320077824 +0000
@@ -51,6 +51,11 @@
 #define getcwd(buf,len) getwd(buf)
 #endif
 
+/* Haiku may define MAXPATHLEN as PATH_MAX without defining PATH_MAX.  */
+#if defined(MAXPATHLEN) && !defined(PATH_MAX)
+#undef MAXPATHLEN
+#endif
+
 #ifdef MAXPATHLEN
 #define GUESSPATHLEN (MAXPATHLEN + 1)
 #else
