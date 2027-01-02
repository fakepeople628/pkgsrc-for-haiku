--- src/futils.cpp.orig	2026-08-30 19:33:50.000000000 +0000
+++ src/futils.cpp	2027-01-02 00:07:45.273154048 +0000
@@ -389,7 +389,9 @@
   return ret.substr(0, idxLastSeparator);
 #else
   try {
-#if defined(_WIN32)
+#if defined(__HAIKU__)
+    return "unknown";
+#elif defined(_WIN32)
     TCHAR pathbuf[MAX_PATH];
     GetModuleFileName(nullptr, pathbuf, MAX_PATH);
     auto path = fs::path(pathbuf);
@@ -404,8 +406,12 @@
     auto path = fs::read_symlink(Internal::stringFormat("/proc/%d/path/a.out", getpid()));
 #elif defined(__unix__)
     auto path = fs::read_symlink("/proc/self/exe");
+#else
+    return "unknown";
 #endif
+#if !defined(__HAIKU__)
     return path.parent_path().string();
+#endif
   } catch (const fs::filesystem_error&) {
     return "unknown";
   }
