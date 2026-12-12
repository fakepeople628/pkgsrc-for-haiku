--- src/daemon/main.c.orig	2026-12-12 10:55:09.569638912 +0000
+++ src/daemon/main.c	2026-12-12 10:55:48.832831488 +0000
@@ -1173,7 +1173,7 @@
         pa_log_info("System appears to not support high resolution timers");
 
     if (conf->lock_memory) {
-#if defined(HAVE_SYS_MMAN_H) && !defined(__ANDROID__)
+#if defined(HAVE_SYS_MMAN_H) && !defined(__ANDROID__) && !defined(__HAIKU__)
         if (mlockall(MCL_FUTURE) < 0)
             pa_log_warn("mlockall() failed: %s", pa_cstrerror(errno));
         else
