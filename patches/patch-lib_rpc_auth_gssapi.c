--- lib/rpc/auth_gssapi.c.orig
+++ lib/rpc/auth_gssapi.c
@@ -5,7 +5,7 @@
 
 #include <stdio.h>
 #include <string.h>
-#include <sys/errno.h>
+#include <errno.h>
 
 #include <gssapi/gssapi.h>
 #include <gssapi/gssapi_generic.h>
