--- lib/sh/netopen.c.orig	2027-01-01 04:32:17.854589440 +0000
+++ lib/sh/netopen.c	2027-01-01 04:32:36.795344896 +0000
@@ -326,6 +326,10 @@
 
 #else /* !HAVE_NETWORK */
 
+#include <bashansi.h>
+#include <bashintl.h>
+#include <shell.h>
+
 int
 netopen (char *path)
 {
