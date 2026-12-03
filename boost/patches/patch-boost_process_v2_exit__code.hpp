--- boost/process/v2/exit_code.hpp.orig
+++ boost/process/v2/exit_code.hpp
@@ -72,7 +72,11 @@
 
 namespace detail
 {
+#if defined(__HAIKU__)
+constexpr native_exit_code_type still_active = (SIGSTOP << 16);
+#else
 constexpr native_exit_code_type still_active = 0x17f;
+#endif
 static_assert(WIFSTOPPED(still_active), "Expected still_active to indicate WIFSTOPPED");
 static_assert(!WIFEXITED(still_active), "Expected still_active to not indicate WIFEXITED");
 static_assert(!WIFSIGNALED(still_active), "Expected still_active to not indicate WIFSIGNALED");
