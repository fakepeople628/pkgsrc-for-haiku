--- glib/tests/unix.c.orig	2026-12-13 01:47:56.303038464 +0000
+++ glib/tests/unix.c	2026-12-13 01:48:27.573571072 +0000
@@ -929,8 +929,8 @@
   GError *error = NULL;
   char *fd_path;
 
-#if defined (__GNU__)
-  g_test_skip ("Querying file path from FD is not supported in GNU hurd");
+#if defined (__GNU__) || defined (__HAIKU__)
+  g_test_skip ("Querying file path from FD is not supported on this platform");
   return;
 #endif
 
