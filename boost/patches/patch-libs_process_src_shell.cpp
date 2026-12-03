--- libs/process/src/shell.cpp.orig
+++ libs/process/src/shell.cpp
@@ -19,7 +19,7 @@
 #if defined(BOOST_PROCESS_V2_WINDOWS)
 #include <windows.h>
 #include <shellapi.h>
-#elif !defined(__OpenBSD__) && !defined(__ANDROID__)
+#elif !defined(__OpenBSD__) && !defined(__ANDROID__) && !defined(__HAIKU__)
 #include <wordexp.h>
 #endif
 
@@ -30,7 +30,7 @@
 {
     return system_category();
 }
-#elif !defined(__OpenBSD__) && !defined(__ANDROID__)
+#elif !defined(__OpenBSD__) && !defined(__ANDROID__) && !defined(__HAIKU__)
 
 struct shell_category_t final : public error_category
 {
@@ -99,7 +99,7 @@
     return input_.c_str();
 }
 
-#elif !defined(__OpenBSD__) && !defined(__ANDROID__)
+#elif !defined(__OpenBSD__) && !defined(__ANDROID__) && !defined(__HAIKU__)
 
 void shell::parse_()
 {
