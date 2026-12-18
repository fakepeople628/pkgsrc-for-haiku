--- libgst/sysdep/posix/files.c.orig	2013-03-23 19:56:26.000000000 +0000
+++ libgst/sysdep/posix/files.c	2026-12-18 04:00:01.410255360 +0000
@@ -58,6 +58,11 @@
 
 #include "gstpriv.h"
 
+#ifdef __HAIKU__
+#include <signal.h>
+#include <sys/socket.h>
+#endif
+
 #ifdef HAVE_SYS_WAIT_H
 #include <sys/wait.h>
 #endif
@@ -254,8 +259,13 @@
   errno = serrno;
 #endif
 
+#ifdef SIGPOLL
+  /* Pass it to the SIGPOLL handler, it might reveal a POLLHUP event.  */
+  raise (SIGPOLL);
+#elif defined SIGIO
   /* Pass it to the SIGIO handler, it might reveal a POLLHUP event.  */
   raise (SIGIO);
+#endif
   _gst_set_signal_handler (SIGCHLD, sigchld_handler);
 }
 
