--- vc/v.c.orig
+++ vc/v.c
@@ -2045,6 +2045,8 @@
 
 // added by module `os`, file: debugger_linux.c.v:3:
 
+#if defined(__linux__)
+
 #if defined(__has_include)
 
 #if __has_include(<sys/ptrace.h>)
@@ -2057,6 +2059,7 @@
 #include <sys/ptrace.h>
 #endif
 
+#endif // defined(__linux__)
 
 #if !defined(_WIN32)
 // added by module `os`, file: fd.c.v:6:
