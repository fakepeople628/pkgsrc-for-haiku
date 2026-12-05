--- lib/rpc/bindresvport.c.orig
+++ lib/rpc/bindresvport.c
@@ -37,7 +37,6 @@
 #include <stdint.h>
 #include <unistd.h>
 #include <sys/types.h>
-#include <sys/errno.h>
 #include <sys/socket.h>
 #include <netinet/in.h>
 #include <gssrpc/rpc.h>
