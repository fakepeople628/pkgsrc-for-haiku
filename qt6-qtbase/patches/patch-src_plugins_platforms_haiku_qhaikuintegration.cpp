--- src/plugins/platforms/haiku/qhaikuintegration.cpp.orig	2026-10-05 15:03:40.000000000 +0000
+++ src/plugins/platforms/haiku/qhaikuintegration.cpp	2026-12-31 23:11:59.878706688 +0000
@@ -16,13 +16,15 @@
 #include <qpa/qwindowsysteminterface.h>
 #include <QtGui/private/qgenericunixeventdispatcher_p.h>
 
+#include <QtGui/private/qgenericunixfontdatabase_p.h>
+
 #include <Application.h>
 
 QT_BEGIN_NAMESPACE
 
 using namespace Qt::StringLiterals;
 
-static long int startApplicationThread(void *data)
+static status_t startApplicationThread(void *data)
 {
     QHaikuApplication *app = static_cast<QHaikuApplication*>(data);
     app->LockLooper();
@@ -60,6 +62,9 @@
     delete m_clipboard;
     m_clipboard = nullptr;
 
+    delete m_fontDatabase;
+    m_fontDatabase = nullptr;
+
     be_app->LockLooper();
     be_app->Quit();
 }
@@ -71,7 +76,16 @@
 
 QPlatformFontDatabase *QHaikuIntegration::fontDatabase() const
 {
-    return QPlatformIntegration::fontDatabase();
+    if (!m_fontDatabase) {
+        if (qEnvironmentVariableIsEmpty("QT_QPA_FONTDIR")) {
+            qputenv("QT_QPA_FONTDIR",
+                    "/boot/system/data/fonts/otfonts");
+        }
+
+        m_fontDatabase = new QGenericUnixFontDatabase;
+    }
+
+    return m_fontDatabase;
 }
 
 QPlatformServices *QHaikuIntegration::services() const
