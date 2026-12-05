$NetBSD$

--- src/gtk/window.cpp.orig
+++ src/gtk/window.cpp
@@ -2256,11 +2256,4 @@
 // Under Unix this is implemented using X11 functions in utilsx11.cpp but we
 // need to have this function under Windows too, so provide at least a stub.
-#ifndef GDK_WINDOWING_X11
-bool wxGetKeyState(wxKeyCode WXUNUSED(key))
-{
-    wxFAIL_MSG(wxS("Not implemented under Windows"));
-    return false;
-}
-#endif // __WINDOWS__
 
 static GdkDisplay* GetDisplay()
