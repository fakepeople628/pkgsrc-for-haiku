$NetBSD$

--- src/lib/util/getopt.c.orig
+++ src/lib/util/getopt.c
@@ -189,8 +189,10 @@
 /* Avoid depending on library functions or files
    whose names are inconsistent.  */
 
+#ifndef __HAIKU__
 char *
 getenv ();
+#endif
 
 static char *
 my_index (const char *str, int chr)
