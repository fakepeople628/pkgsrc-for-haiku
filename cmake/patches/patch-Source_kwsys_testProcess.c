--- Source/kwsys/testProcess.c.orig	2026-12-25 10:21:29.427032576 +0000
+++ Source/kwsys/testProcess.c	2026-12-25 10:22:01.249298944 +0000
@@ -30,6 +30,10 @@
 #  include <unistd.h>
 #endif
 
+#if defined(__HAIKU__)
+#  include <be/kernel/OS.h> /* disable_debugger() API. */
+#endif
+
 /* Platform-specific sleep functions. */
 
 #if defined(__BEOS__) && !defined(__ZETA__)
