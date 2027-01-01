--- src/plugins/platforms/haiku/qhaikuintegration.h.orig	2026-12-31 23:03:55.457441280 +0000
+++ src/plugins/platforms/haiku/qhaikuintegration.h	2026-12-31 23:08:33.008650752 +0000
@@ -11,6 +11,7 @@
 class QHaikuClipboard;
 class QHaikuScreen;
 class QHaikuServices;
+class QPlatformFontDatabase;
 
 class QHaikuIntegration : public QPlatformIntegration
 {
@@ -35,6 +36,7 @@
     QHaikuClipboard *m_clipboard;
     QHaikuScreen *m_screen;
     mutable QHaikuServices *m_services = nullptr;
+    mutable QPlatformFontDatabase *m_fontDatabase = nullptr;
 };
 
 QT_END_NAMESPACE
