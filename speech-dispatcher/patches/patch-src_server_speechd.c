--- src/server/speechd.c.orig	2025-03-17 09:15:28.000000000 +0000
+++ src/server/speechd.c	2026-12-14 07:41:58.022282240 +0000
@@ -29,6 +29,8 @@
 #include <sys/stat.h>
 #include <sys/socket.h>
 #include <sys/un.h>
+#include <stddef.h>
+#include <string.h>
 #include <stdint.h>
 #ifdef USE_LIBSYSTEMD
 #include <systemd/sd-daemon.h>
@@ -38,6 +40,11 @@
 #include <sys/filio.h>	/* Needed for FIONREAD on Solaris */
 #endif
 
+#ifndef SUN_LEN
+#define SUN_LEN(sun) \
+       (offsetof(struct sockaddr_un, sun_path) + strlen((sun)->sun_path))
+#endif
+
 #include "speechd.h"
 
 /* Declare dotconf functions and data structures*/
@@ -128,7 +135,7 @@
 #ifndef HAVE_DAEMON
 /* Added by Willie Walker - daemon is a common, but not universal, extension.
  */
-static int daemon(int nochdir, int noclose)
+static int speechd_daemon(int nochdir, int noclose)
 {
 	int fd, i;
 
@@ -150,7 +157,7 @@
 	}
 
 	if (!noclose) {
-		if (fd = open("/dev/null", O_RDWR) >= 0) {
+		if ((fd = open("/dev/null", O_RDWR)) >= 0) {
 			for (i = 0; i < 3; i++) {
 				dup2(fd, i);
 			}
@@ -161,6 +168,9 @@
 	}
 	return 0;
 }
+#define SPEECHD_DAEMON speechd_daemon
+#else
+#define SPEECHD_DAEMON daemon
 #endif /* HAVE_DAEMON */
 
 /* --- DEBUGGING --- */
@@ -1378,7 +1388,7 @@
 	/* Fork, set uid, chdir, etc. */
 	if (spd_mode == SPD_MODE_DAEMON) {
 		MSG(4, "Daemon mode, forking\n");
-		if (daemon(0, 0)) {
+		if (SPEECHD_DAEMON(0, 0)) {
 			FATAL("Can't fork child process");
 		}
 		/* Re-create the pid file under this process */
