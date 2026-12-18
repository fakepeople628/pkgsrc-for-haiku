--- lib-src/getopt.c.orig	2026-12-18 03:08:08.854065152 +0000
+++ lib-src/getopt.c	2026-12-18 03:08:27.310378496 +0000
@@ -62,6 +62,9 @@
 
 #ifndef ELIDE_CODE
 
+#include <string.h>
+
+
 
 /* This needs to come after some library #include
    to get __GNU_LIBRARY__ defined.  */
