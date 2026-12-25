--- nspr/pr/include/prtypes.h.orig	2026-12-25 01:53:36.088342528 +0000
+++ nspr/pr/include/prtypes.h	2026-12-25 01:54:07.383516672 +0000
@@ -63,7 +63,7 @@
 #define PR_CALLBACK_DECL
 #define PR_STATIC_CALLBACK(__x) static __x
 
-#elif defined(__declspec)
+#elif defined(__declspec) && !defined(HAIKU)
 
 #define PR_EXPORT(__type) extern __declspec(dllexport) __type
 #define PR_EXPORT_DATA(__type) extern __declspec(dllexport) __type
