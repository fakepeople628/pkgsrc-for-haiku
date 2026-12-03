$NetBSD$

Use POSIX named shared memory on Haiku instead of System V IPC.

--- nspr/pr/include/md/_linux.h.orig
+++ nspr/pr/include/md/_linux.h
@@ -313,4 +313,6 @@
-#ifndef ANDROID
+#if defined(__HAIKU__)
+#define PR_HAVE_POSIX_NAMED_SHARED_MEMORY
+#elif !defined(ANDROID)
 #define _PR_HAVE_SYSV_SEMAPHORES
 #define PR_HAVE_SYSV_NAMED_SHARED_MEMORY
 #endif
