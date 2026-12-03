--- src/unix/utilsx11.cpp.orig
+++ src/unix/utilsx11.cpp
@@ -911,2 +911,6 @@
-    return wxGetKeyStateX11(key);
+#if !defined(__WXGTK__) || defined(GDK_WINDOWING_X11)
+    return wxGetKeyStateX11(key);
+#else
+    return false;
+#endif
 }
