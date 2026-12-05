--- src/unix/mediactrl.cpp.orig
+++ src/unix/mediactrl.cpp
@@ -336,7 +336,7 @@
 // callback for when it is - the purpose of which is to tell
 // GStreamer to play the video in our control
 //-----------------------------------------------------------------------------
-#ifdef __WXGTK__
+#if defined(__WXGTK__) && defined(GDK_WINDOWING_X11)
 extern "C" {
 static gint gtk_window_realize_callback(GtkWidget* widget,
                                         wxGStreamerMediaBackend* be)
@@ -765,6 +765,7 @@
 //-----------------------------------------------------------------------------
 void wxGStreamerMediaBackend::SetupXOverlay()
 {
+#if !defined(__WXGTK__) || defined(GDK_WINDOWING_X11)
     // Use the xoverlay extension to tell gstreamer to play in our window
 #ifdef __WXGTK__
     if (!gtk_widget_get_realized(m_ctrl->m_wxwindow))
@@ -802,6 +803,7 @@
 #endif
     } // end if GtkPizza realized
 #endif
+#endif // !defined(__WXGTK__) || defined(GDK_WINDOWING_X11)
 }
 
 //-----------------------------------------------------------------------------
