--- src/unix/mediactrl.cpp.orig
+++ src/unix/mediactrl.cpp
@@ -41,3 +41,5 @@
 #ifdef __WXGTK__
     #include <gtk/gtk.h>
+#ifdef GDK_WINDOWING_X11
     #include <gdk/gdkx.h>
+#endif
     #include "wx/gtk/private/gtk2-compat.h"
