--- lib/rpc/clnt_generic.c.orig
+++ lib/rpc/clnt_generic.c
@@ -40,7 +40,7 @@
 #include <string.h>
 #include <gssrpc/rpc.h>
 #include <sys/socket.h>
-#include <sys/errno.h>
+#include <errno.h>
 #include <netdb.h>
 
 /*
