--- src/api/c/libspeechd.c.orig	2026-12-14 07:48:40.275251200 +0000
+++ src/api/c/libspeechd.c	2026-12-14 07:49:29.593756160 +0000
@@ -29,6 +29,15 @@
 #include <netinet/tcp.h>
 #include <netinet/in.h>
 #include <sys/un.h>
+
+#include <stddef.h>
+#include <string.h>
+
+#ifndef SUN_LEN
+#define SUN_LEN(sun) \
+        (offsetof(struct sockaddr_un, sun_path) + strlen((sun)->sun_path))
+#endif
+
 #include <arpa/inet.h>
 #include <unistd.h>
 
