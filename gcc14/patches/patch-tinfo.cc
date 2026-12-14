--- libstdc++-v3/libsupc++/tinfo.cc.orig	2026-12-11 11:38:28.537919488 +0000
+++ libstdc++-v3/libsupc++/tinfo.cc	2026-12-11 11:39:11.370671616 +0000
@@ -30,6 +30,15 @@
 ~type_info ()
 { }
 
+#ifdef __HAIKU__
+#ifndef __GXX_MERGED_TYPEINFO_NAMES
+#define __GXX_MERGED_TYPEINFO_NAMES 0
+#endif
+#ifndef __GXX_TYPEINFO_EQUALITY_INLINE
+#define __GXX_TYPEINFO_EQUALITY_INLINE 0
+#endif
+#endif
+
 #if !__GXX_TYPEINFO_EQUALITY_INLINE
 
 #if __cplusplus > 202002L
