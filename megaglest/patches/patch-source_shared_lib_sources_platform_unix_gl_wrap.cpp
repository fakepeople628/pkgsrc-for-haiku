--- source/shared_lib/sources/platform/unix/gl_wrap.cpp
+++ source/shared_lib/sources/platform/unix/gl_wrap.cpp
@@ -12,7 +12,9 @@
 #include <stdexcept>
 #include <cassert>
 
+#if !defined(__HAIKU__)
 #include <GL/glx.h>
+#endif
 
 #include "opengl.h"
 #include "sdl_private.h"
@@ -32,7 +34,7 @@
 // ======================================
 //	Global Fcs  
 // ======================================
-#if !defined(__APPLE__)
+#if !defined(__APPLE__) && !defined(__HAIKU__)
 void createGlFontBitmaps(uint32 &base, const string &type, int size, int width,
 						 int charCount, FontMetrics &metrics) {
 
@@ -158,6 +160,23 @@
 	NOIMPL;
 }
 
+
+#elif defined(__HAIKU__)
+
+// Haiku does not provide GLX. Normal font rendering should use FTGL.
+// Fail explicitly if the legacy GLX font path is requested.
+void createGlFontBitmaps(uint32 &base, const string &type, int size, int width,
+                                                 int charCount, FontMetrics &metrics) {
+        throw std::runtime_error(
+                "Legacy GLX bitmap fonts are not supported on Haiku; use FTGL.");
+}
+
+void createGlFontOutlines(uint32 &base, const string &type, int width,
+                                                  float depth, int charCount, FontMetrics &metrics) {
+        throw std::runtime_error(
+                "Legacy GLX font outlines are not supported on Haiku; use FTGL.");
+}
+
 #endif
 
 }}//end namespace 
