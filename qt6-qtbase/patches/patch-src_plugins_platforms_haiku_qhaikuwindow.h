--- src/plugins/platforms/haiku/qhaikuwindow.h.orig	2026-12-31 13:27:56.658767872 +0000
+++ src/plugins/platforms/haiku/qhaikuwindow.h	2026-12-31 13:28:36.872939520 +0000
@@ -85,6 +85,7 @@
 
 private:
     Qt::WindowStates m_windowState;
+    Qt::MouseButtons m_lastButtons;
 };
 
 QT_END_NAMESPACE
