--- src/pulsecore/core-util.c.orig	2026-12-12 09:57:02.107741184 +0000
+++ src/pulsecore/core-util.c	2026-12-12 09:57:53.525860864 +0000
@@ -3249,7 +3249,7 @@
     if ((h = pa_get_host_name_malloc()))
         return h;
 
-#if !defined(OS_IS_WIN32) && !defined(__ANDROID__)
+#if !defined(OS_IS_WIN32) && !defined(__ANDROID__) && !defined(__HAIKU__)
     /* If no hostname was set we use the POSIX hostid. It's usually
      * the IPv4 address.  Might not be that stable. */
     return pa_sprintf_malloc("%08lx", (unsigned long) gethostid());
