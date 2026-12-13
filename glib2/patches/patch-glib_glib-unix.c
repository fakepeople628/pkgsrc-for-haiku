$NetBSD: patch-glib_glib-unix.c,v 1.2 2026/04/24 08:02:58 mrg Exp $

Fix build on NetBSD.

--- glib/glib-unix.c.orig	2026-03-16 06:53:50.000000000 -0700
+++ glib/glib-unix.c	2026-04-24 00:41:49.040268939 -0700
@@ -49,6 +49,7 @@
 #include <fcntl.h>
 #include <stdlib.h>   /* for fdwalk */
 #include <string.h>
+#include <sys/param.h> /* for MAXPATHLEN */
 #include <sys/types.h>
 #include <pwd.h>
 #include <unistd.h>
@@ -983,6 +984,7 @@
 
   return g_strdup (kf.kf_path);
 #elif defined (__APPLE__) || defined (__NetBSD__) || defined (__OpenBSD__)
+# ifdef F_GETPATH
   char file_path[MAXPATHLEN] = {0};
 
   if (fcntl (fd, F_GETPATH, file_path) < 0)
@@ -996,7 +998,12 @@
     }
 
   return g_strdup (file_path);
-#elif defined (__GNU__)
+# else
+  g_set_error (error, G_FILE_ERROR, G_FILE_ERROR_NOSYS,
+               "g_unix_fd_query_path() not supported");
+  return NULL;
+# endif
+#elif defined (__GNU__) || defined (__HAIKU__)
   /*
    * Hurd allows to open("/dev/fd/%u") to open the very same fd, but it's not
    * possible to get the file name from it, see:
@@ -1004,7 +1011,7 @@
    * - https://gitlab.gnome.org/GNOME/glib/-/commit/8c3fda5c8d3
    */
   g_set_error (error, G_FILE_ERROR, G_FILE_ERROR_NOSYS,
-               "g_unix_fd_query_path() not supported on HURD");
+               "g_unix_fd_query_path() not supported on this platform");
   return NULL;
 #else
   #error "g_unix_fd_query_path() not supported on this platform"
