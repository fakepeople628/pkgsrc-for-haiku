--- avahi-daemon/sd-daemon.c.orig	2026-12-12 05:05:35.695205888 +0000
+++ avahi-daemon/sd-daemon.c	2026-12-12 05:05:50.842006528 +0000
@@ -32,7 +32,13 @@
 #include <sys/stat.h>
 #include <sys/socket.h>
 #include <sys/un.h>
+
+#ifdef __HAIKU__
+#include <fcntl.h>
+#else
 #include <sys/fcntl.h>
+#endif
+
 #include <netinet/in.h>
 #include <stdlib.h>
 #include <errno.h>
