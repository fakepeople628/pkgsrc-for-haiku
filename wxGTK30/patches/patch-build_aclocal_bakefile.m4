$NetBSD$

--- build/aclocal/bakefile.m4.orig
+++ build/aclocal/bakefile.m4
@@ -387,6 +387,7 @@
       powerpc-apple-macos* | \
       *-*-freebsd* | *-*-openbsd* | *-*-netbsd* | *-*-gnu* | *-*-k*bsd*-gnu | \
       *-*-mirbsd* | \
+      *-*-haiku* | \
       *-*-sunos4* | \
       *-*-osf* | \
       *-*-dgux5* | \
@@ -442,6 +443,13 @@
         else
             SONAME_FLAG="-Wl,-soname,"
         fi
+        USE_SOVERSION=1
+        USE_SOVERLINUX=1
+        USE_SOTWOSYMLINKS=1
+      ;;
+
+      *-*-haiku* )
+        SONAME_FLAG="-Wl,-soname,"
         USE_SOVERSION=1
         USE_SOVERLINUX=1
         USE_SOTWOSYMLINKS=1
