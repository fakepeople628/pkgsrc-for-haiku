--- libstdc++-v3/acinclude.m4.orig	2026-12-23 23:18:16.431489024 +0000
+++ libstdc++-v3/acinclude.m4	2026-12-23 23:19:56.240123904 +0000
@@ -689,7 +689,7 @@
   # Stuff in the actual top level.  Currently only used by libsupc++ to
   # get unwind* headers from the libgcc dir.
   #TOPLEVEL_INCLUDES='-I$(toplevel_srcdir)/libgcc -I$(toplevel_srcdir)/include'
-  TOPLEVEL_INCLUDES='-I$(toplevel_srcdir)/libgcc'
+  TOPLEVEL_INCLUDES='-I$(toplevel_builddir)/libgcc -I$(toplevel_srcdir)/libgcc'
 
   # Now, export this to all the little Makefiles....
   AC_SUBST(GLIBCXX_INCLUDES)
