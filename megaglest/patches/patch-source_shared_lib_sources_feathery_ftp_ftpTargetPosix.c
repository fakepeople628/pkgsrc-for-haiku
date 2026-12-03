$NetBSD$

--- source/shared_lib/sources/feathery_ftp/ftpTargetPosix.c.orig
+++ source/shared_lib/sources/feathery_ftp/ftpTargetPosix.c
@@ -22,7 +22,7 @@
 #include <sys/types.h>
 #include <sys/stat.h>
 
-#if defined(__APPLE__)
+#if defined(__APPLE__) || defined(__HAIKU__)
 #include <sys/select.h>
 #include <sys/time.h>
 #endif
